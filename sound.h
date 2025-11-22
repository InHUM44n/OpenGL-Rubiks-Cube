#pragma once

#include "portaudio.h"
#include <string>

// Manages sound files and playback
// Only sllows WAV files (raw PCM)
class SoundManager
{
public:
    static void playSound(const std::string& fileName);
};