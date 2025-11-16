#pragma once

#include "portaudio.h"
#include <string>

// Manages sound files and playback
// Only sllows WAV files (raw PCM)
class SoundManager
{
public:
    static void playSound(const std::string& fileName);
private:
    struct WavData {
        int sampleRate;
        int channels;
        int16_t* samples;
        size_t totalFrames;
        size_t cursor;
    };
};