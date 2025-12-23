package com.example.myapp;

public class AudioBridge {
    static {
        System.loadLibrary("audio_mixer_android");
    }

    public static native void start();
    public static native void stop();
    public static native void setVolume(float volume);
}
