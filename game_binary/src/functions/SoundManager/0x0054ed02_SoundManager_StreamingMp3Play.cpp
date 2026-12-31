
// 0x0054ed02 SoundManager::StreamingMp3Play (Mac; MMOBUGS StreamingPlay; our earlier name PlayAudioStream)
// ECX=this (ESI), 1 stack param (filePath), RET 4
// callee-saved: ESI, EDI

extern "C" int __cdecl stricmp(const char*, const char*);
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" __declspec(dllimport) int __stdcall AIL_open_stream(int driverHandle, char* filePath, int flags);  // 0x005e33c8 AIL_open_stream
extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_volume_levels(int stream, float left, float right);          // 0x005e33cc AIL_set_stream_volume_levels
extern "C" __declspec(dllimport) void __stdcall AIL_start_stream(int stream);                                    // 0x005e33d0 AIL_start_stream

#include "SoundManager.h"
void SoundManager::StreamingMp3Play(char* filePath)   // 0x0054ed02
{
    if (StreamHandle != 0) {
        if (stricmp(filePath, StreamFile) == 0 && StreamingMp3Status() == 2) { // 0x0054ee69
            ToggleStreamPause(); // 0x0054ed8f
            return;
        }
        StreamingStop();   // 0x0054edb1
    }
    strcpy(StreamFile, filePath);
    StreamHandle = AIL_open_stream(DigitalDriver, StreamFile, 0); // 0x005e33c8
    if (StreamHandle != 0) {
        AIL_set_stream_volume_levels(StreamHandle, StreamVolume, StreamVolume); // 0x005e33cc
        AIL_start_stream(StreamHandle); // 0x005e33d0
    }
}
