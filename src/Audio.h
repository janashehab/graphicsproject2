#pragma once
#include "miniaudio.h"

class Audio {
public:
    bool init();
    void update(float dt, bool moving, bool horror);
    void playCreaking();
    void playMonitor();
    void playOxygen();
    void stopInteraction();
    void playTransition();
    void cleanup();

private:
    ma_engine engine;

    ma_sound footsteps;
    ma_sound creaking;
    ma_sound whispers;
    ma_sound transition;
    ma_sound ambience;
    ma_sound background;
    ma_sound monitor;
    ma_sound oxygen;

    bool initialized = false;
    float whisperTimer = 0.0f;
};