#ifdef __ANDROID__
#include "android.hpp"
#include <jni.h>
#include <cstdint>
#include <mutex>
extern void ima_native_platform_state(std::uint32_t) noexcept;
extern void ima_native_shutdown();
namespace {
JavaVM* imaVm=nullptr;
jclass imaClass=nullptr;
jmethodID imaQuery=nullptr,imaRequest=nullptr;
std::mutex imaJavaMutex;
}
extern "C" JNIEXPORT void JNICALL Java_com_teammio_iminiaudio_IMiniAudioLifecycle_nativeInstall(JNIEnv* env,jclass type) {
    std::lock_guard<std::mutex> lock(imaJavaMutex);
    env->GetJavaVM(&imaVm);
    if(imaClass)env->DeleteGlobalRef(imaClass);
    imaClass=static_cast<jclass>(env->NewGlobalRef(type));
    imaQuery=env->GetStaticMethodID(type,"recordingPermission","()I");
    imaRequest=env->GetStaticMethodID(type,"requestRecordingPermission","()I");
    if(env->ExceptionCheck()){env->ExceptionClear();imaQuery=nullptr;imaRequest=nullptr;}
}
extern "C" JNIEXPORT void JNICALL Java_com_teammio_iminiaudio_IMiniAudioLifecycle_nativeState(JNIEnv*,jclass,jint flags) {
    ima_native_platform_state(static_cast<std::uint32_t>(flags));
}
extern "C" JNIEXPORT void JNICALL Java_com_teammio_iminiaudio_IMiniAudioLifecycle_nativeShutdown(JNIEnv*,jclass) { ima_native_shutdown(); }
namespace ima {
int android_recording_permission(bool request) {
    // Copy a local reference before calling Java: lifecycle signals may re-enter native control.
    JavaVM* vm=nullptr;JNIEnv* env=nullptr;jclass type=nullptr;jmethodID method=nullptr;bool attached=false;
    {
        std::lock_guard<std::mutex> lock(imaJavaMutex);vm=imaVm;
        if(!vm || !imaClass)return -1;
        auto status=vm->GetEnv(reinterpret_cast<void**>(&env),JNI_VERSION_1_6);
        if(status==JNI_EDETACHED){if(vm->AttachCurrentThread(&env,nullptr)!=JNI_OK)return -1;attached=true;}
        else if(status!=JNI_OK)return -1;
        type=static_cast<jclass>(env->NewLocalRef(imaClass));method=request?imaRequest:imaQuery;
    }
    int result=-1;
    if(type && method)result=env->CallStaticIntMethod(type,method);
    if(env->ExceptionCheck()){env->ExceptionClear();result=-1;}
    if(type)env->DeleteLocalRef(type);
    if(attached)vm->DetachCurrentThread();
    return result;
}
}
#endif
