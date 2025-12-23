# Project: Mobile Low-Latency Audio Mixer

## Overview

This project is a functional prototype of a mobile application for Android that serves as a real-time, low-latency audio mixer. Inspired by Voicemeeter Banana, the application allows users to capture microphone input, control its volume, and route the audio to two separate Bluetooth output devices simultaneously. The core of the application is a high-performance audio engine written in C++ using Google's Oboe library, controlled by a user interface built with Flutter.

## Implemented Style, Design, and Features

*   **UI Layer (Flutter/Dart):** Provides the user interface (sliders, buttons) for controlling the audio engine.
*   **Communication Bridge (Platform Channels):** A `MethodChannel` is used to send commands and data between the Flutter UI and the native Android code.
*   **Native Android Layer (Kotlin):** Manages Android-specific features, permissions, and hosts the native C++ library.
*   **JNI Bridge (Java Native Interface):** A C++ wrapper that exposes the `AudioEngine` functions to the Java/Kotlin world.
*   **Audio Engine (C++/Oboe):** The core of the application, written in C++17 with the Oboe library for low-latency audio processing.

## Current Plan

1.  **Project Setup:**
    *   Add `google_fonts` and `provider` to `pubspec.yaml`.
    *   Configure `android/app/build.gradle.kts` for C++ (Oboe, Prefab, CMake).
    *   Create `CMakeLists.txt` to define the native build.
    *   Add necessary permissions to `AndroidManifest.xml`.
2.  **C++ Audio Engine:**
    *   Implement `AudioEngine.h` and `AudioEngine.cpp` with Oboe to manage one input (mic) and two output streams.
    *   Implement the real-time audio callback `onAudioReady`.
3.  **JNI & Native Bridge:**
    *   Create `native-bridge.cpp` to expose C++ functions to the JVM.
    *   Create `AudioBridge.java` to declare native methods.
4.  **Flutter UI & Theming:**
    *   Update `lib/main.dart` to build a visually appealing and intuitive interface.
    *   Implement a theme using `google_fonts` and a modern color palette.
    *   Connect the UI to the native backend using `MethodChannel`.
    *   Use `provider` for state management.
5.  **Testing and Refinement:**
    *   Run the application and verify that audio is correctly routed.
    *   Debug any latency or audio artifact issues.
    *   Ensure the UI is responsive and provides good user feedback.

