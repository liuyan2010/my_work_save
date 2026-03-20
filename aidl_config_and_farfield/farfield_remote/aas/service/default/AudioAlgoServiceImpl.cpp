/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#include "AudioAlgoServiceImpl.h"

#include <android-base/logging.h>
#include "DummyImpl.h"

#ifdef DOLBY_ENABLE
#include <unordered_map>
#include <thread>
#include "DmsParams.h"
#endif

namespace aidl {
namespace amazon {
namespace hardware {
namespace aas {

    AudioAlgoServiceImpl::AudioAlgoServiceImpl() {
#ifdef LIBASP
        asp_set_event_callback(&onEvent, this);
#endif // LIBASP
#ifdef DOLBY_ENABLE
        listenDolbyStatusRetry();
#endif
    }

    AudioAlgoServiceImpl::~AudioAlgoServiceImpl() {
#ifdef LIBASP
        asp_unset_event_callback(&onEvent);
#endif // LIBASP
#ifdef DOLBY_ENABLE
        releaseDms();
#endif
    }

#ifdef DOLBY_ENABLE
    bool AudioAlgoServiceImpl::listenDolbyStatus() {
        std::lock_guard<std::mutex> lk(mDmslk);
        if (mConnected) {
            LOG(DEBUG) << "AudioAlgoServiceImpl::listenDolbyStatus already connected, return";
            return mConnected;
        }
        mDolbyService = dolby::DmsHal::create();
        if (mDolbyService == nullptr) {
            LOG(ERROR) << "AudioAlgoServiceImpl Failed to create DmsHal instance" << std::endl;
            return mConnected;
        }

        if (mClient == nullptr) {
            mClient = std::make_shared<DmsCallback>(mDolbyService, this);
        }

        mDolbyService->registerClient(mClient, DOLBY_CLIENT_NATIVE_SERVICE, reinterpret_cast<uint64_t>(mClient.get()));
        if (mDeathRecipient == nullptr) {
            mDeathRecipient = std::make_shared<DmsDeathRecipient>(this);
        }
        mDolbyService->linkToDeath(mDeathRecipient);
        mConnected = true;

        LOG(DEBUG) << "AudioAlgoServiceImpl DmsHal Callback registered.";

        return mConnected;
    }

    void AudioAlgoServiceImpl::listenDolbyStatusRetry() {
        LOG(DEBUG) << "AudioAlgoServiceImpl listenDolbyStatusRetry starting";
        std::thread([this]() {
            int n = 5;
            while (!listenDolbyStatus() && n > 0) {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                LOG(DEBUG) << "AudioAlgoServiceImpl listenDolbyStatusRetry retry " << n;
                --n;
            }
        }).detach();
    }

    AudioAlgoServiceImpl::DmsDeathRecipient::DmsDeathRecipient(AudioAlgoServiceImpl* audioAlgoServiceImpl)
        :mAudioAlgoServiceImpl(audioAlgoServiceImpl) {}

    void AudioAlgoServiceImpl::DmsDeathRecipient::onBinderDied() {
        LOG(DEBUG) << "AudioAlgoServiceImpl DmsDeathRecipient::onBinderDied ";
        mAudioAlgoServiceImpl-> dmsDeathHandle();
        mAudioAlgoServiceImpl-> listenDolbyStatusRetry();
    }

    AudioAlgoServiceImpl::DmsCallback::DmsCallback(std::shared_ptr<dolby::IDmsHal> dolbyService
        , AudioAlgoServiceImpl* audioAlgoServiceImpl)
        : mDolbyService(dolbyService)
        , mAudioAlgoServiceImpl(audioAlgoServiceImpl) {}

    void AudioAlgoServiceImpl::DmsCallback::onDapParamUpdate(const std::vector<uint8_t>&) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::DmsCallback onDapParamUpdate Callback triggered";
        std::unordered_map<int32_t, std::string> paramNames = {
            {DMS_INTF_PARAM_DAP_ON, "DMS_INTF_PARAM_DAP_ON"},
            {DMS_INTF_PARAM_DECODER_CP, "DMS_INTF_PARAM_DECODER_CP"},
            {DMS_INTF_PARAM_DECODER_DV, "DMS_INTF_PARAM_DECODER_DV"},
            {DMS_INTF_PARAM_SPATIALIZER_ACTIVE, "DMS_INTF_PARAM_SPATIALIZER_ACTIVE"},
            {DMS_INTF_PARAM_GAME_DAP_EFFECT_ACTIVE, "DMS_INTF_PARAM_GAME_DAP_EFFECT_ACTIVE"},
        };

        bool dolbyOn = false;
        for (const auto& param : paramNames) {
            int64_t value = mDolbyService->getIntParam(param.first);
            LOG(DEBUG) << param.second << " -> " << value;
            if (value == 1) {
                dolbyOn = true;
                break;
            }
        }
        LOG(DEBUG) << "AudioAlgoServiceImpl onDapParamUpdate dolbyOn " << dolbyOn;
        mAudioAlgoServiceImpl->updateDolbyStatus(dolbyOn);
    }

    void AudioAlgoServiceImpl::updateDolbyStatus(bool enabled) {
#ifdef LIBASP
        auto module = getASPModule();
        if (module == nullptr) {
            LOG(DEBUG) << "AudioAlgoServiceImpl getASPModule EINVAL " ;
            return;
        }

        size_t* reply_size = nullptr;
        void* reply_data = nullptr;

        int32_t cmd_code = asp_cmd_type_t::ASP_CMD_SET_SFX_BYPASS;
        //1 (bypass), 0 (not bypass)
        int32_t in_cmdData = static_cast<int32_t>(enabled);
        // 0 for global
        int ret = module->command(0, cmd_code, sizeof(in_cmdData), static_cast<const void*>(&in_cmdData),
            reply_size, reply_data);

        LOG(INFO) << "AudioAlgoServiceImpl updateDolbyStatus command, cmd_code, " << cmd_code
            << " in_cmdData, "<< in_cmdData
            << " sizeof(in_cmdData), " << sizeof(in_cmdData)
            << " return status, " << ret;
#else
     LOG(INFO) << "AudioAlgoServiceImpl updateDolbyStatus LIBASP is not supported." ;
#endif
    }

    void AudioAlgoServiceImpl::dmsDeathHandle() {
        LOG(DEBUG) << "AudioAlgoServiceImpl dmsDeathHandle" ;
        std::lock_guard<std::mutex> lk(mDmslk);
        if (mClient != nullptr) {
            mClient.reset();
            mClient = nullptr;
        }
        if (mDolbyService != nullptr) {
            mDolbyService.reset();
            mDolbyService = nullptr;
        }
        if (mDeathRecipient != nullptr) {
            mDeathRecipient.reset();
            mDeathRecipient = nullptr;
        }
        mConnected = false;
    }

    void AudioAlgoServiceImpl::releaseDms() {
        LOG(DEBUG) << "AudioAlgoServiceImpl releaseDms";
        if (mDolbyService == nullptr) {
            return;
        }
        mDolbyService->unregisterClient(mClient, DOLBY_CLIENT_NATIVE_SERVICE, reinterpret_cast<uint64_t>(mClient.get()));
        mDolbyService->unlinkToDeath(mDeathRecipient);

        dmsDeathHandle();
    }

#endif

#ifdef LIBASP
    std::shared_ptr<ASPModule> AudioAlgoServiceImpl::getASPModule() {
        if (aspModule == nullptr) {
            std::lock_guard<std::mutex> l(service_mutex_);
            aspModule = std::make_shared<ASPModule>();
        }

        return aspModule;
    }
#endif // LIBASP

    std::shared_ptr<AudioAlgoModule> AudioAlgoServiceImpl::getModule(int64_t moduleHandler) {
        if (moduleHandler == 0) {
            return nullptr;
        }

        for (std::list<std::shared_ptr<AudioAlgoModule>>::iterator iter = moduleList.begin() ; iter != moduleList.end() ; ++iter) {
            if (reinterpret_cast<int64_t>(iter->get()) == moduleHandler) {
                return *iter;
            }
        }

        return nullptr;
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::createModule(AudioAlgoModuleType in_type, int64_t* _aidl_return) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::createModule type: " << static_cast<int>(in_type);

        *_aidl_return = 0;

        switch (in_type) {
            case AudioAlgoModuleType::ASP: {
#ifdef LIBASP
                *_aidl_return = reinterpret_cast<int64_t>(getASPModule().get());
#endif // LIBASP
                break;
            }

            case AudioAlgoModuleType::DUMMY: {
                std::lock_guard<std::mutex> l(service_mutex_);
                std::shared_ptr<DummyImpl> newDummy = ::ndk::SharedRefBase::make<DummyImpl>();
                moduleList.push_back(newDummy);
                *_aidl_return = reinterpret_cast<int64_t>(newDummy.get());
                break;
            }

            default: {
                break;
            }
        }

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::destroyModule(int64_t in_handler, bool* _aidl_return) {

        LOG(DEBUG) << "AudioAlgoServiceImpl::destroyModule";

#ifdef LIBASP
        if (aspModule && in_handler == reinterpret_cast<int64_t>(aspModule.get())) {
            aspModule.get()->destroy_all_pipeline();
            aspModule.reset();
            *_aidl_return = true;
            return ndk::ScopedAStatus::ok();
        }

#endif // LIBASP

        auto module = getModule(in_handler);

        if (module != nullptr) {
            std::lock_guard<std::mutex> l(service_mutex_);

            for (std::list<std::shared_ptr<AudioAlgoModule>>::iterator iter = moduleList.begin() ; iter != moduleList.end() ; ++iter) {
                if (reinterpret_cast<int64_t>(iter->get()) == in_handler) {
                    iter->reset();
                    moduleList.erase(iter);
                    break;
                }
            }

            *_aidl_return = true;
        } else {
            *_aidl_return = false;
        }

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::getDummy(int64_t in_handler, std::shared_ptr<IDummy>* _aidl_return) {
        auto module = getModule(in_handler);

        if (module == nullptr) {
            *_aidl_return = nullptr;
        } else {
            *_aidl_return = std::static_pointer_cast<IDummy>(std::static_pointer_cast<DummyImpl>(module));
        }

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::command(int64_t in_pipelineHandler,
        int32_t in_cmdCode, const std::vector<uint8_t>& in_cmdData, std::optional<std::vector<uint8_t>>* out_replyData,
        int32_t* _aidl_return) {

        LOG(ERROR) << "AudioAlgoServiceImpl::command";

#ifdef LIBASP

        auto module = getASPModule();
        if (module == nullptr) {
            *_aidl_return = -EINVAL;
            return ndk::ScopedAStatus::ok();
        }

        size_t _reply_size = 0;
        size_t* reply_size = nullptr;
        void* reply_data = nullptr;

        if (*out_replyData != std::nullopt) {
            _reply_size = out_replyData->value().size();
            reply_size = &_reply_size;
            reply_data = out_replyData->value().data();
        }

        *_aidl_return = module->command(in_pipelineHandler, in_cmdCode, in_cmdData.size(), static_cast<const void*>(in_cmdData.data()),
            reply_size, reply_data);

        if (reply_size != nullptr && *reply_size != out_replyData->value().size()) {
            out_replyData->value().resize(*reply_size);
        }
#else
        (void) in_pipelineHandler;
        (void) in_cmdCode;
        (void) in_cmdData;
        (void) out_replyData;
        _aidl_return = 0;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::createPipeline(AspPipelineType in_type,
        int64_t in_in_format, int64_t in_in_channels, int64_t in_in_sample_rate, int64_t in_out_format,
        int64_t in_out_channels, int64_t in_out_sample_rate, int64_t* _aidl_return) {

        LOG(DEBUG) << "AudioAlgoServiceImpl::createPipeline: " << static_cast<int>(in_type);

#ifdef LIBASP

        auto module = getASPModule();

        if (module == nullptr) {
            *_aidl_return = 0;
            return ndk::ScopedAStatus::ok();
        }

        if (in_type < AspPipelineType(0) || in_type >= AspPipelineType::ASP_PIPELINE_TYPE_COUNT) {
            *_aidl_return = 0;
            return ndk::ScopedAStatus::ok();
        }

        *_aidl_return = module->create_pipeline(asp_pipeline_type_t(in_type),
            static_cast<asp_audio_format_t>(in_in_format),
            static_cast<unsigned int>(in_in_channels),
            static_cast<unsigned int>(in_in_sample_rate),
            static_cast<asp_audio_format_t>(in_out_format),
            static_cast<unsigned int>(in_out_channels),
            static_cast<unsigned int>(in_out_sample_rate));

#else

        (void) in_type;
        (void) in_in_format;
        (void) in_in_channels;
        (void) in_in_sample_rate;
        (void) in_out_format;
        (void) in_out_channels;
        (void) in_out_sample_rate;
        *_aidl_return = 0;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus AudioAlgoServiceImpl::destroyPipeline(int64_t in_pipelineHandler, int32_t* _aidl_return) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::destroyPipeline";

#ifdef LIBASP

        auto module = getASPModule();

        if (module == nullptr) {
            *_aidl_return = -EINVAL;
            return ndk::ScopedAStatus::ok();
        }

        *_aidl_return = module->destroy_pipeline(in_pipelineHandler);

#else

        (void) in_pipelineHandler;
        _aidl_return = 0;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::process(int64_t in_pipelineHandler,
        const std::vector<uint8_t>& in_in_buf, int64_t in_in_sample_count,
        std::optional<std::vector<uint8_t>>* out_out_buf, int64_t out_out_sample_count,
        int32_t in_delay_ns, const TimeSpec& in_time_stamp, int32_t* _aidl_return) {

        LOG(DEBUG) << "AudioAlgoServiceImpl::process";

#ifdef LIBASP

        auto module = getASPModule();

        if (module == nullptr) {
            *_aidl_return = -EINVAL;
            return ndk::ScopedAStatus::ok();
        }

        const void* in_buf = static_cast<const void*>(in_in_buf.data());
        size_t in_sample_count = in_in_sample_count;
        void* out_buf = (*out_out_buf == std::nullopt) ? nullptr : out_out_buf->value().data();
        size_t out_sample_count = out_out_sample_count;
        struct timespec time_stamp;
        time_stamp.tv_sec = (long) in_time_stamp.tv_sec;
        time_stamp.tv_nsec = (long) in_time_stamp.tv_nsec;

        *_aidl_return = module->process(in_pipelineHandler, in_buf, &in_sample_count, out_buf, &out_sample_count,
            (int)in_delay_ns, time_stamp);

#else

        (void) in_pipelineHandler;
        (void) in_in_buf;
        (void) in_in_sample_count;
        (void) out_out_buf;
        (void) out_out_sample_count;
        (void) in_delay_ns;
        (void) in_time_stamp;
        *_aidl_return = 0;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::setExtRefSyncStatus(int64_t in_pipelineHandler,
        AspRefSyncStatus in_sync_status, int32_t* _aidl_return) {

        LOG(DEBUG) <<"AudioAlgoServiceImpl::setExtRefSyncStatus";

#ifdef LIBASP

        auto module = getASPModule();

        if (module == nullptr) {
            *_aidl_return = false;
            return ndk::ScopedAStatus::ok();
        }

        asp_ref_sync_status_t sync_status = asp_ref_sync_status_t(in_sync_status);

        *_aidl_return = module->set_ext_ref_sync_status(in_pipelineHandler, sync_status);

#else

        (void) in_pipelineHandler;
        (void) in_sync_status;
        *_aidl_return = -EINVAL;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::setDevice(int64_t in_pipelineHandler,
        int32_t in_devices, int32_t* _aidl_return) {

        LOG(DEBUG) <<"AudioAlgoServiceImpl::setDevice";

#ifdef LIBASP

        auto module = getASPModule();

        if (module == nullptr) {
            LOG(DEBUG) <<"Failed to get module:  !!!!";
            return ndk::ScopedAStatus::ok();
        }

        *_aidl_return = module->set_device(in_pipelineHandler,
            (asp_devices_t) in_devices);

#else

        (void) in_pipelineHandler;
        (void) in_devices;
        *_aidl_return = -EINVAL;

#endif // LIBASP

        return ndk::ScopedAStatus::ok();
    }

    void AudioAlgoServiceImpl::binderDiedCallbackAidl(void* cookie_ptr) {
        LOG(DEBUG) << "Audio Algo Client died!!";

        auto cookie = static_cast<binder_died_cookie_t*>(cookie_ptr);
        auto listeners = cookie->listeners;
        auto binder = cookie->binder;

        for (ListenerList::iterator it = listeners->begin(); it != listeners->end(); ++it) {
            if ((*it)->asBinder().get() == binder) {
                LOG(DEBUG) << "Find and delete saved listener";
                listeners->erase(it);
                break;
            }
        }
    }

    void AudioAlgoServiceImpl::onEvent(void* user_data, int what, size_t arg_size, const void* arg) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::onEvent";
        static_cast<AudioAlgoServiceImpl*>(user_data)->notifyListeners(what, arg_size, arg);
    }

    void AudioAlgoServiceImpl::notifyListeners(int what, size_t arg_size, const void* arg) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::notifyListeners";
        std::lock_guard<std::mutex> l(service_mutex_);

        for (ListenerList::iterator it = listeners_.begin(); it != listeners_.end(); ++it) {

            std::vector<uint8_t> in_arg;
            in_arg.assign((uint8_t*)arg, (uint8_t*)arg + arg_size);

            (*it)->onCallback((int32_t) what, in_arg);
        }
    }

    ::ndk::ScopedAStatus AudioAlgoServiceImpl::registerListener(const std::shared_ptr<IAspEventCallback>& listener,
        int32_t* _aidl_return) {

        LOG(DEBUG) << "AudioAlgoServiceImpl::registerListener";

        std::lock_guard<std::mutex> l(service_mutex_);

        *_aidl_return = 0;

        if(listener == nullptr){

            std::string message = "Couldn't init the callback since the pointer is null!!";

            LOG(ERROR) << message;

            *_aidl_return = -EINVAL;

            return ndk::ScopedAStatus::ok();
        }

        // check whether this is a duplicate
        for (ListenerList::iterator it = listeners_.begin(); it != listeners_.end(); ++it) {
            if ((*it)->asBinder().get() == listener->asBinder().get()) {
                return ndk::ScopedAStatus::ok();
            }
        }

        listeners_.push_back(listener);

        // LinkToDeath callback
        death_recipient_ = ::ndk::ScopedAIBinder_DeathRecipient(AIBinder_DeathRecipient_new(binderDiedCallbackAidl));
        cookie.binder = listener->asBinder().get();
        cookie.listeners = &listeners_;

        binder_status_t linkRet =
                AIBinder_linkToDeath(listener->asBinder().get(), death_recipient_.get(), &cookie);
        if (linkRet != ::STATUS_OK) {
            LOG(ERROR) <<"!!!!  Cannot link to death !!!! " << linkRet;
            *_aidl_return = -EINVAL;
            return ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_NULL_POINTER, "Couldn't link to death !!");
        }

        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus AudioAlgoServiceImpl::unregisterListener(
        const std::shared_ptr<::aidl::amazon::hardware::aas::IAspEventCallback>& listener,
        int32_t* _aidl_return) {
        LOG(DEBUG) << "AudioAlgoServiceImpl::unregisterListener";

        if (listener == NULL) {
            return ndk::ScopedAStatus::ok();
        }

        std::lock_guard<std::mutex> l(service_mutex_);

        *_aidl_return = -EINVAL;

        for (ListenerList::iterator it = listeners_.begin(); it != listeners_.end(); ++it) {
            if ((*it)->asBinder().get() == listener->asBinder().get()) {
                LOG(DEBUG) << "Find and delete saved listener";
                AIBinder_unlinkToDeath(listener->asBinder().get(), death_recipient_.get(), nullptr);
                listeners_.erase(it);
                *_aidl_return = 0;
                break;
            }
        }

        return ndk::ScopedAStatus::ok();
    }


} // namespace aas
} // namespace hardware
} // namespace amazon
} // namespace aidl

#ifdef LIBASP
// This is a workaround for compiling error of asp_set_device in asp.h.
// Delete it once the libasp is updated

int asp_set_device(struct asp_pipeline_t* pipeline, asp_devices_t devices) {
    (void)pipeline;
    (void)devices;
    LOG(ERROR)  << "error: asp_set_device not available";

    return -EINVAL;
}

#endif // LIBASP
