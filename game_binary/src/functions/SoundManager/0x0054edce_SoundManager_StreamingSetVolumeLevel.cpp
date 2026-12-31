extern "C" {
    __declspec(dllimport) void __stdcall AIL_set_stream_volume_levels(int stream, float left, float right);  // 0x005e33cc IAT: AIL_set_stream_volume_levels
}


// 0x0054edce SoundManager::StreamingSetVolumeLevel (MMOBUGS; our earlier name SetAudioVolume): StreamVolume and the open stream's volume
#include "SoundManager.h"
void SoundManager::StreamingSetVolumeLevel(float vol)   // 0x0054edce
{
    StreamVolume = vol;
    if (StreamHandle != 0) {
        AIL_set_stream_volume_levels(StreamHandle, vol, vol); // 0x005e33cc
    }
}
