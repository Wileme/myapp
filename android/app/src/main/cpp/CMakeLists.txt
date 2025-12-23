cmake_minimum_required(VERSION 3.22.1)

project(audio_mixer_android C CXX)

add_library(audio_mixer_android SHARED
        native-bridge.cpp
        AudioEngine.cpp)



find_library(log-lib log)

# Oboe
find_package(oboe REQUIRED)

target_link_libraries(audio_mixer_android
        oboe::oboe
        android
        ${log-lib})
