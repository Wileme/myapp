#include "AudioEngine.h"
#include <android/log.h>

#define LOG_TAG "AudioEngine"
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

AudioEngine::AudioEngine() {
    // Create a recording stream
    oboe::AudioStreamBuilder inBuilder;
    inBuilder.setDirection(oboe::Direction::Input)
            ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
            ->setSharingMode(oboe::SharingMode::Exclusive)
            ->setFormat(oboe::AudioFormat::Float)
            ->setChannelCount(oboe::ChannelCount::Mono)
            ->setInputPreset(oboe::InputPreset::VoiceCommunication)
            ->setDataCallback(this);

    // Create two playback streams
    oboe::AudioStreamBuilder outBuilder;
    outBuilder.setDirection(oboe::Direction::Output)
            ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
            ->setSharingMode(oboe::SharingMode::Shared)
            ->setFormat(oboe::AudioFormat::Float)
            ->setChannelCount(oboe::ChannelCount::Mono)
            ->setDataCallback(this);

    oboe::Result result = inBuilder.openManagedStream(mRecordingStream);
    if (result != oboe::Result::OK) {
        ALOGE("Failed to create recording stream. Error: %s", oboe::convertToText(result));
    }

    result = outBuilder.openManagedStream(mPlayStream1);
    if (result != oboe::Result::OK) {
        ALOGE("Failed to create play stream 1. Error: %s", oboe::convertToText(result));
    }

    result = outBuilder.openManagedStream(mPlayStream2);
    if (result != oboe::Result::OK) {
        ALOGE("Failed to create play stream 2. Error: %s", oboe::convertToText(result));
    }
}

AudioEngine::~AudioEngine() {
    stop();
}

void AudioEngine::start() {
    if (mRecordingStream && mPlayStream1 && mPlayStream2) {
        oboe::Result result = mRecordingStream->requestStart();
        if (result != oboe::Result::OK) {
            ALOGE("Failed to start recording stream. Error: %s", oboe::convertToText(result));
        } else {
             mIsRecording = true;
        }

        result = mPlayStream1->requestStart();
        if (result != oboe::Result::OK) {
            ALOGE("Failed to start play stream 1. Error: %s", oboe::convertToText(result));
        }

        result = mPlayStream2->requestStart();
        if (result != oboe::Result::OK) {
            ALOGE("Failed to start play stream 2. Error: %s", oboe::convertToText(result));
        }
    } else {
        ALOGE("Audio streams are not initialized.");
    }
}

void AudioEngine::stop() {
    if (mRecordingStream) {
        mRecordingStream->requestStop();
         mIsRecording = false;
    }
    if (mPlayStream1) {
        mPlayStream1->requestStop();
    }
    if (mPlayStream2) {
        mPlayStream2->requestStop();
    }
}

void AudioEngine::setVolume(float volume) {
    mVolume = volume;
}

oboe::DataCallbackResult AudioEngine::onAudioReady(oboe::AudioStream *oboeStream, void *audioData, int32_t numFrames) {
    if (oboeStream->getDirection() == oboe::Direction::Input) {
        return oboe::DataCallbackResult::Continue;
    }

    float buffer[numFrames];

    oboe::ResultWithValue<int32_t> result = mRecordingStream->read(buffer, numFrames, 0);

    if (result != oboe::Result::OK) {
        ALOGW("Recording stream read error: %s", oboe::convertToText(result.error()));
        memset(audioData, 0, numFrames * sizeof(float));
    } else {
        int32_t framesRead = result.value();
        for (int i = 0; i < framesRead; ++i) {
            static_cast<float*>(audioData)[i] = buffer[i] * mVolume;
        }

        if (framesRead < numFrames) {
            memset(static_cast<float*>(audioData) + framesRead, 0, (numFrames - framesRead) * sizeof(float));
        }
    }

    return oboe::DataCallbackResult::Continue;
}
