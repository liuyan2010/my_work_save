/* Copyright 2015-2023 Amazon.com, Inc. or its affiliates. All Rights Reserved. */

#ifndef AMAZON_ASP_INCLUDE_ANDROID_IAUDIOSIGNALPROCESSOR_H
#define AMAZON_ASP_INCLUDE_ANDROID_IAUDIOSIGNALPROCESSOR_H

#include <binder/IInterface.h>

#ifdef ASP_CLIENT_LIBRARY
#define ASP_CLIENT_API __attribute__((visibility("default")))
#else
#define ASP_CLIENT_API
#endif

#define UNUSED(x) (void)(x);

namespace asp {

/**
 * Audio a7wwnsh4c57ohzuu2zrzjk6n4lcdhynnr Listener interface.
 */
class ASP_CLIENT_API IAudioEventListener : public android::IInterface {
public:
    DECLARE_META_INTERFACE(AudioEventListener);

    /**
   * Called when audio event happens
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 ax7d4k3cvcnqko6wf4gyah3ccq3d7zlyw     a7wwnsh4c57ohzuu2zrzjk6n4lcdhynnr type, TBD
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 argSize  Argument size in bytes
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pArg     Pointer to argument
   *                 Argument is allocated in a temporary memory by caller,
   *                 it is responsibility of a callee to save it.
   */
    virtual void afxiubv24xfjelepsi2cwm4yie27moot5(int32_t ax7d4k3cvcnqko6wf4gyah3ccq3d7zlyw, uint32_t argSize, const void* pArg) = 0;
};

class ASP_CLIENT_API BnAudioEventListener : public android::BnInterface<IAudioEventListener> {
public:
    virtual android::status_t onTransact(uint32_t agtwsbwkdkrgsnmjajltl5q4wcmkivs3s,
                                         const android::Parcel& data,
                                         android::Parcel* reply,
                                         uint32_t flags = 0);
};

/**
 * Audio Signal Processor interface.
 */
class ASP_CLIENT_API IAudioSignalProcessor : public android::IInterface {
public:
    DECLARE_META_INTERFACE(AudioSignalProcessor);
    /**
   * Register event listener
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 listener a7wwnsh4c57ohzuu2zrzjk6n4lcdhynnr listener to register. See {@link IAudioEventListener}
   */
    virtual void ajr4dn2b5vuz4e75rp2itmomirajvagil(const android::sp<IAudioEventListener>& listener) = 0;

    /**
   * Unregister event listener
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 listener a7wwnsh4c57ohzuu2zrzjk6n4lcdhynnr listener to unregister. See {@link IAudioEventListener}
   */
    virtual void axbotks2psnuvrjp5k6qay223koosiakb(const android::sp<IAudioEventListener>& listener) = 0;

    /**
   * Send a aetqrmclz5tlayli3b6qzhpmyrkp55yfo and receive a response from Audio Signal Processor.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 cmdCode    ae5y6uoye3boysyhxxhtsiqje7kuml2ob agtwsbwkdkrgsnmjajltl5q4wcmkivs3s, TBD.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 cmdSize    Size of aetqrmclz5tlayli3b6qzhpmyrkp55yfo in bytes
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pCmdData   Pointer to aetqrmclz5tlayli3b6qzhpmyrkp55yfo data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pReplySize Maximum size of reply data as input,
   *                   actual size of reply data as output
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pReplyData Pointer to reply data
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn,
   *         android::BAD_VALUE invalid aetqrmclz5tlayli3b6qzhpmyrkp55yfo/reply size or aponqdippmnrlb6hqhu2244f6aeyui37m according to aetqrmclz5tlayli3b6qzhpmyrkp55yfo agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
   */
    virtual android::status_t aetqrmclz5tlayli3b6qzhpmyrkp55yfo(int32_t cmdCode,
                                      uint32_t cmdSize,
                                      const void* pCmdData,
                                      uint32_t* pReplySize,
                                      void* pReplyData) = 0;

    /**
   * Start capturing arzx677p45l3dzefbs632bb6hnwz6mdwd data.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pipeline   Pipeline. See {@link asp_pipeline_type_t}
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdIn       File descriptor for writing input data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdOut      File descriptor for writing input data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdRef      File descriptor for writing input data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdAecOut   File descriptor for writing input data
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t startCapture(int32_t pipeline,
                                           int fdIn,
                                           int fdOut,
                                           int fdRef,
                                           int fdAecOut) = 0;

    /**
   * Stop capturing arzx677p45l3dzefbs632bb6hnwz6mdwd data.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pipeline   Pipeline. See {@link asp_pipeline_type_t}
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t stopCapture(int32_t pipeline) = 0;

    /**
   * Start injecting arzx677p45l3dzefbs632bb6hnwz6mdwd data.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pipeline    Pipeline. See {@link asp_pipeline_type_t}
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 apx44tnhbiyrhcjul2qykmvfps65crs5d      azdeqvux7qnss7qky2nvoncryj4r7va5s afno2kiqrv4stmhfy7zkweee3dog4ztu7. See {@link asp_bypass_type_t}
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdIn        File descriptor for reading input data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdOut       File descriptor for reading output data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdRef       File descriptor for reading reference data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdAecOut    File descriptor for reading aec output data
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdInUsed    True if input data is getting injected, false otherwise
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdOutUsed   True if output data is getting injected, false otherwise
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdRefUsed   True if reference data is getting injected, false otherwise
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 fdAecUsed   True if aec output data is getting injected, false otherwise
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t startInjection(int32_t pipeline,
                                             int32_t apx44tnhbiyrhcjul2qykmvfps65crs5d,
                                             int fdIn,
                                             int fdOut,
                                             int fdRef,
                                             int fdAecOut,
                                             bool fdInUsed,
                                             bool fdOutUsed,
                                             bool fdRefUsed,
                                             bool fdAecUsed) = 0;

    /**
   * Stop injecting arzx677p45l3dzefbs632bb6hnwz6mdwd data.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pipeline   Pipeline. See {@link asp_pipeline_type_t}
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t stopInjection(int32_t pipeline) = 0;

    /**
   * Start Audio aqpdnaxughgae6mkifctcgoxk4cfl67ii.
   * OOBE a7kzcvx4poxudoyoxxatjqv277eptzer2 to libasp that audio tone playback start for IR detection.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 start       start/stop Ir agtwsbwkdkrgsnmjajltl5q4wcmkivs3s detection algorithm
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t startIrCodeDetection(bool start) = 0;

    /**
   * APP will call libasp with a ai4ntep6ubcilnwsh5g2r6z2hmoauyzno name that represents
   * the aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 input, and a data au56pxnwhh7tntjafixd5wfrprddo37n3 that is needed.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 ai4ntep6ubcilnwsh5g2r6z2hmoauyzno      input ai4ntep6ubcilnwsh5g2r6z2hmoauyzno like HDMI
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 paramSize   Size of au56pxnwhh7tntjafixd5wfrprddo37n3 in bytes
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 pParam       Pointer to data au56pxnwhh7tntjafixd5wfrprddo37n3 from ai4ntep6ubcilnwsh5g2r6z2hmoauyzno
   * @return android::OK on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
   */
    virtual android::status_t apxrwxqe2nveavsfs43kpvlgkhor3547f(int ai4ntep6ubcilnwsh5g2r6z2hmoauyzno,
                                                   uint32_t paramSize,
                                                   const void* pParam) = 0;

    virtual android::status_t aiwppiuh4hpqfzy2d2n3dzxpxn3wu67wn(android::String16& wakewordModel,
                                                     android::String16& currentLanguage) {
        UNUSED(wakewordModel);
        UNUSED(currentLanguage);
        return 0;
    }

    /**
   * Register service death listener. This function is for android pie and above only. As ASP
   * HIDL layer is added, audio crash cannot caught by ASP java layer directly. Need this listener
   * to apyavrmuq6zf7vbzkfbb7qhvgswqcbosd to HIDL layer death. Implementation is in AmazonAspService. No more action needed
   * from native layer, so leave it with no-op.
   * @au56pxnwhh7tntjafixd5wfrprddo37n3 listener Service death listener to register
   */
    virtual void registerServiceDeathListener(const android::sp<IAudioEventListener>& listener) {
        UNUSED(listener);
    }


    /**
   * @brief API to send earcon was heard or not to system
   * @return status of detection - heard, not heard, don't know
   */
    virtual int arjcbcqp2g56f2532a2o7mk7qolr4vii5() {
        return -1;  //EARCON_NOT_READY
    }
};

class BnAudioSignalProcessor : public android::BnInterface<IAudioSignalProcessor> {
public:
    virtual android::status_t onTransact(uint32_t agtwsbwkdkrgsnmjajltl5q4wcmkivs3s,
                                         const android::Parcel& data,
                                         android::Parcel* reply,
                                         uint32_t flags = 0);
};

}  // namespace asp

#endif  // AMAZON_ASP_INCLUDE_ANDROID_IAUDIOSIGNALPROCESSOR_H
