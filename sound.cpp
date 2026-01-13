#include "sound.h"

#define DR_WAV_IMPLEMENTATION

#include "dr_wav.h"
#include <memory>
#include <iostream>

// play a single sound
void SoundManager::playSound(const std::string& fileName)
{
    drwav wav;
    std::string path = std::string("sounds/") + fileName;
    if (!drwav_init_file(&wav, path.c_str(), NULL)) {
        std::cout << std::string("Error: File ") << fileName << " failed to load!" << std::endl;
    }
    // allocate buffer
    size_t totalSamples = wav.totalPCMFrameCount * wav.channels;
    int16_t* data = (int16_t*)malloc(totalSamples * sizeof(int16_t));
    // read into buffer (16-bit PCM)
    drwav_read_pcm_frames_s16(&wav, wav.totalPCMFrameCount, data);
    // clean up wav struct
    drwav_uninit(&wav);
    
    // initialize PortAudio
    Pa_Initialize();
    
    if (Pa_GetDefaultOutputDevice() == paNoDevice)
        return;
    
    PaStreamParameters outParams;
    outParams.device = Pa_GetDefaultOutputDevice();
    outParams.channelCount = wav.channels;
    outParams.sampleFormat = paInt16;
    outParams.suggestedLatency = Pa_GetDeviceInfo(outParams.device)->defaultLowOutputLatency;
    outParams.hostApiSpecificStreamInfo = nullptr;
    
    PaStream* stream;
    Pa_OpenStream(
        &stream,
        nullptr,
        &outParams,
        wav.sampleRate,
        paFramesPerBufferUnspecified,
        paNoFlag,
        nullptr,
        nullptr);
    Pa_StartStream(stream);
    Pa_WriteStream(stream, data, wav.totalPCMFrameCount);
    
    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

    free(data);
}
