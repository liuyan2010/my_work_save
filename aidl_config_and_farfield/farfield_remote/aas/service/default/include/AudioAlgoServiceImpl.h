/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <aidl/amazon/hardware/aas/BnAudioAlgoService.h>
#include <mutex>
#include <list>
#include "AudioAlgoModule.h"
#ifdef LIBASP
#include "ASPModule.h"
#endif // LIBASP
#ifdef DOLBY_ENABLE
#include <unordered_map>
#include "DmsHal.h"
#include "IDmsHalClient.h"
#endif

namespace aidl {
namespace amazon {
namespace hardware {
namespace aas {

typedef struct binder_died_cookie {
    AIBinder* binder;
    std::vector<std::shared_ptr<IAspEventCallback>>* listeners;
} binder_died_cookie_t;

class AudioAlgoServiceImpl : public BnAudioAlgoService {
public:

    AudioAlgoServiceImpl();
    ~AudioAlgoServiceImpl();

    ::ndk::ScopedAStatus createModule(AudioAlgoModuleType in_type, int64_t* _aidl_return) override;

    ::ndk::ScopedAStatus destroyModule(int64_t in_handler, bool* _aidl_return) override;

    ::ndk::ScopedAStatus getDummy(int64_t in_handler, std::shared_ptr<IDummy>* _aidl_return) override;

    ::ndk::ScopedAStatus registerListener(const std::shared_ptr<IAspEventCallback>& in_cbk,
        int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus unregisterListener(const std::shared_ptr<IAspEventCallback>& in_cbk,
        int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus command(int64_t in_pipelineHandler,
        int32_t in_cmdCode, const std::vector<uint8_t>& in_cmdData, std::optional<std::vector<uint8_t>>* out_replyData,
        int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus createPipeline(AspPipelineType in_type,
        int64_t in_in_format, int64_t in_in_channels, int64_t in_in_sample_rate, int64_t in_out_format,
        int64_t in_out_channels, int64_t in_out_sample_rate, int64_t* _aidl_return) override;

    ::ndk::ScopedAStatus destroyPipeline(int64_t in_pipelineHandler, int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus process(int64_t in_pipelineHandler,
        const std::vector<uint8_t>& in_in_buf, int64_t in_in_sample_count,
        std::optional<std::vector<uint8_t>>* out_out_buf, int64_t out_out_sample_count,
        int32_t in_delay_ns, const TimeSpec& in_time_stamp, int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus setExtRefSyncStatus(int64_t in_pipelineHandler, AspRefSyncStatus in_sync_status, int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus setDevice(int64_t in_pipelineHandler, int32_t in_devices, int32_t* _aidl_return) override;

protected:
    std::list<std::shared_ptr<AudioAlgoModule>> moduleList;
    std::shared_ptr<AudioAlgoModule> getModule(int64_t moduleHandler);

    #ifdef LIBASP

    std::shared_ptr<ASPModule> aspModule;
    std::shared_ptr<ASPModule> getASPModule();

    #endif

#ifdef DOLBY_ENABLE
    bool listenDolbyStatus();
    void updateDolbyStatus(bool enabled);
    void dmsDeathHandle();
    void releaseDms();
    void listenDolbyStatusRetry();

    class DmsCallback : public dolby::IDmsHalClient {
    public:
        DmsCallback(std::shared_ptr<dolby::IDmsHal> dolbyService,
            AudioAlgoServiceImpl* audioAlgoServiceImpl);
        void onDapParamUpdate(const std::vector<uint8_t>&) override;
    private:
        std::shared_ptr<dolby::IDmsHal> mDolbyService;
        std::shared_ptr<AudioAlgoServiceImpl> mAudioAlgoServiceImpl;
    };

    class DmsDeathRecipient : public dolby::IDmsHalDeathRecipient {
    public:
        DmsDeathRecipient(AudioAlgoServiceImpl* audioAlgoServiceImpl);
        ~DmsDeathRecipient() {
        }
        virtual void onBinderDied() override;
    private:
        std::shared_ptr<AudioAlgoServiceImpl> mAudioAlgoServiceImpl;
    };

    std::shared_ptr<dolby::IDmsHal> mDolbyService;
    std::shared_ptr<dolby::IDmsHalClient> mClient;
    std::shared_ptr<dolby::IDmsHalDeathRecipient> mDeathRecipient;
    bool mConnected = false;
    std::mutex mDmslk;

#endif


    // ASP event callback
    ::ndk::ScopedAIBinder_DeathRecipient death_recipient_;
    static void onEvent(void* user_data, int what, size_t arg_size, const void* arg);
    static void binderDiedCallbackAidl(void* cookie_ptr);

    void notifyListeners(int what, size_t arg_size, const void* arg);

    typedef std::vector<std::shared_ptr<IAspEventCallback> > ListenerList;

    std::mutex service_mutex_;
    ListenerList listeners_;
    binder_died_cookie_t cookie;

};

} // namespace aas
} // namespace hardware
} // namespace amazon
} // namespace aidl
