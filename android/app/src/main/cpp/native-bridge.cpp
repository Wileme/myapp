#include <jni.h>
#include "AudioEngine.h"

static AudioEngine engine;

extern "C" {

JNIEXPORT void JNICALL
Java_com_example_myapp_AudioBridge_start(JNIEnv *env, jclass type) {
    engine.start();
}

JNIEXPORT void JNICALL
Java_com_example_myapp_AudioBridge_stop(JNIEnv *env, jclass type) {
    engine.stop();
}

JNIEXPORT void JNICALL
Java_com_example_myapp_AudioBridge_setVolume(JNIEnv *env, jclass type, jfloat volume) {
    engine.setVolume(volume);
}

} // extern "C"
