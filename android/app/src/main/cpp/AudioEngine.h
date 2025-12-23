#ifndef AUDIO_ENGINE_H
#define AUDIO_ENGINE_H

#include <oboe/Oboe.h>

class AudioEngine : public oboe::AudioStreamDataCallback {
public:
    AudioEngine();
    ~AudioEngine();

    void start();
    void stop();
    void setRecording(bool isRecording);
    void setVolume(float volume);

    oboe::DataCallbackResult onAudioReady(oboe::AudioStream *oboeStream, void *audioData, int32_t numFrames) override;

private:
    oboe::ManagedStream mRecordingStream;
    oboe::ManagedStream mPlayStream1;
    oboe::ManagedStream mPlayStream2;

    float mVolume = 1.0f;
    bool mIsRecording = false;
};

#endif // AUDIO_ENGINE_H
