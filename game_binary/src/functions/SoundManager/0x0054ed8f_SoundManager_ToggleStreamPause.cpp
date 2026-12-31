
// 0x0054ed8f SoundManager::ToggleStreamPause
// ESI=this, no stack params

extern "C" __declspec(dllimport) void __stdcall AIL_pause_stream(int, int);  // 0x005e33c4 AIL_pause_stream

#include "SoundManager.h"
void SoundManager::ToggleStreamPause()   // 0x0054ed8f
{
    switch (StreamingMp3Status()) { // 0x0054ee69
    case 1:
        AIL_pause_stream(StreamHandle, 1); // 0x005e33c4
        break;
    case 2:
        AIL_pause_stream(StreamHandle, 0); // 0x005e33c4
        break;
    }
}
