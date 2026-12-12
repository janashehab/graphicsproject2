#pragma once
#include "miniaudio.h"

class Audio {
public:
    // Load sounds once, then update them in the main loop
    bool init();
    void update(float dt, bool moving, bool horror);
    void playCreaking();
    void playMonitor();
    void playOxygen();
    void stopInteraction();
    void playTransition();
    void cleanup();

private:
    ma_engine engine; // handles audio playback

    ma_sound footsteps;
    ma_sound creaking;
    ma_sound whispers;
    ma_sound transition;
    ma_sound ambience;
    ma_sound background;
    ma_sound monitor;
    ma_sound oxygen;

    bool initialized = false; // only use sounds after loading succeeds
    float whisperTimer = 0.0f; // time since whispers stopped playing
};