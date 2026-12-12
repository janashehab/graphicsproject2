// Compile the miniaudio implementation in this file only
#define MINIAUDIO_IMPLEMENTATION
#include "Audio.h"
#include <iostream>

// Initialize audio and load sounds
bool Audio::init()
{
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS)
    {
        std::cout << "Audio engine failed\n";
        return false;
    }

    // Load all ten sounds
    ma_sound* sounds[] = {
        &footsteps,
        &creaking,
        &whispers,
        &transition,
        &ambience,
        &background,
        &monitor,
        &oxygen,
        &clock,
        &tv
    };

    // Keep the paths in the same order as the sound pointers
    const char* paths[] = {
        PROJECT_ROOT "/assets/sounds/footsteps.mp3",
        PROJECT_ROOT "/assets/sounds/creaking.mp3",
        PROJECT_ROOT "/assets/sounds/whispers.mp3",
        PROJECT_ROOT "/assets/sounds/transition.mp3",
        PROJECT_ROOT "/assets/sounds/ambience.mp3",
        PROJECT_ROOT "/assets/sounds/background.mp3",
        PROJECT_ROOT "/assets/sounds/monitor.mp3",
        PROJECT_ROOT "/assets/sounds/oxygen.mp3",
        PROJECT_ROOT "/assets/sounds/clock.mp3",
        PROJECT_ROOT "/assets/sounds/tv.mp3"
    };

    for (int i = 0; i < 10; i++)
    {
        if (ma_sound_init_from_file(&engine, paths[i], 0,
                                    NULL, NULL, sounds[i]) != MA_SUCCESS)
        {
            std::cout << "Failed to load: " << paths[i] << "\n";

            // Release only the sounds that loaded successfully
            for (int j = 0; j < i; j++)
            {
                ma_sound_uninit(sounds[j]);
            }

            ma_engine_uninit(&engine);
            return false;
        }
    }

    // Sounds that repeat continuously
    ma_sound_set_looping(&footsteps, MA_TRUE);
    ma_sound_set_looping(&ambience, MA_TRUE);
    ma_sound_set_looping(&background, MA_TRUE);

    // Set sound volumes
    ma_sound_set_volume(&footsteps, 1.0f);
    ma_sound_set_volume(&creaking, 0.65f);
    ma_sound_set_volume(&whispers, 0.65f);
    ma_sound_set_volume(&transition, 0.25f);
    ma_sound_set_volume(&ambience, 0.6f);
    ma_sound_set_volume(&background, 0.65f);
    ma_sound_set_volume(&monitor, 0.65f);
    ma_sound_set_volume(&oxygen, 0.9f);
    ma_sound_set_volume(&clock, 0.8f);
    ma_sound_set_volume(&tv, 0.7f);

    // Slow down the footstep recording to better match player movement
    ma_sound_set_pitch(&footsteps, 0.8f);

    initialized = true;
    return true;
}

// Update sounds every frame
void Audio::update(float dt, bool moving, bool horror)
{
    if (initialized == false)
        return;

    // Footsteps only while moving
    if (moving == true)
    {
        // Do not restart the recording every frame
        if (ma_sound_is_playing(&footsteps) == false)
        {
            ma_sound_start(&footsteps);
        }
    }
    else
    {
        ma_sound_stop(&footsteps);
    }

    // Horror mode sounds
    if (horror == true)
    {
        // Stop normal background music
        ma_sound_stop(&background);

        // Play horror ambience
        if (ma_sound_is_playing(&ambience) == false)
        {
            ma_sound_start(&ambience);
        }

        // Wait eight seconds between whisper recordings
        if (ma_sound_is_playing(&whispers) == false)
        {
            whisperTimer += dt;

            if (whisperTimer >= 8.0f)
            {
                ma_sound_seek_to_pcm_frame(&whispers, 0);
                ma_sound_start(&whispers);
                whisperTimer = 0.0f;
            }
        }
    }
    else
    {
        // Stop horror sounds
        ma_sound_stop(&ambience);
        ma_sound_stop(&whispers);
        whisperTimer = 0.0f;

        // Play normal background music
        if (ma_sound_is_playing(&background) == false)
        {
            ma_sound_start(&background);
        }
    }
}

// Play metal creaking sound
void Audio::playCreaking()
{
    if (initialized == false)
        return;

    stopInteraction(); // avoid overlapping object sounds

    // Start the recording from the beginning
    ma_sound_seek_to_pcm_frame(&creaking, 0);
    ma_sound_start(&creaking);
}

// Play heart monitor sound
void Audio::playMonitor()
{
    if (initialized == false)
        return;

    stopInteraction(); // avoid overlapping object sounds

    // Start the recording from the beginning
    ma_sound_seek_to_pcm_frame(&monitor, 0);
    ma_sound_start(&monitor);
}

// Play oxygen tank sound
void Audio::playOxygen()
{
    if (initialized == false)
        return;

    stopInteraction(); // avoid overlapping object sounds

    // Start the recording from the beginning
    ma_sound_seek_to_pcm_frame(&oxygen, 0);
    ma_sound_start(&oxygen);
}

// Play clock sound
void Audio::playClock()
{
    if (initialized == false)
        return;

    stopInteraction(); // avoid overlapping object sounds

    // Start the recording from the beginning
    ma_sound_seek_to_pcm_frame(&clock, 0);
    ma_sound_start(&clock);
}

// Play TV sound
void Audio::playTV()
{
    if (initialized == false)
        return;

    stopInteraction(); // avoid overlapping object sounds

    // Start the recording from the beginning
    ma_sound_seek_to_pcm_frame(&tv, 0);
    ma_sound_start(&tv);
}

// Stop object interaction sounds
void Audio::stopInteraction()
{
    if (initialized == false)
        return;

    ma_sound_stop(&creaking);
    ma_sound_stop(&monitor);
    ma_sound_stop(&oxygen);
    ma_sound_stop(&clock);
    ma_sound_stop(&tv);
}

// Play sound when switching scenes
void Audio::playTransition()
{
    if (initialized == false)
        return;

    ma_sound_seek_to_pcm_frame(&transition, 0);
    ma_sound_start(&transition);
}

// Release audio resources
void Audio::cleanup()
{
    if (initialized == false)
        return;

    ma_sound_uninit(&footsteps);
    ma_sound_uninit(&creaking);
    ma_sound_uninit(&whispers);
    ma_sound_uninit(&transition);
    ma_sound_uninit(&ambience);
    ma_sound_uninit(&background);
    ma_sound_uninit(&monitor);
    ma_sound_uninit(&oxygen);
    ma_sound_uninit(&clock);
    ma_sound_uninit(&tv);

    // Release the engine after all sounds have been released
    ma_engine_uninit(&engine);

    initialized = false;
}