
// 0x0054ee69 SoundManager::StreamingMp3Status
extern "C" __declspec(dllimport) int __stdcall AIL_stream_status(int); // 0x005e33b4 AIL_stream_status

#include "SoundManager.h"
// 0x0054ee69
StreamingStatus SoundManager::StreamingMp3Status()   // 0x0054ee69 (0 none, 1 playing, 2 paused)
{
    if (!StreamHandle) return (StreamingStatus)0;
    switch (AIL_stream_status(StreamHandle)) { // 0x005e33b4
    case 2: return (StreamingStatus)0;
    case 4: return (StreamingStatus)1;
    case 8: return (StreamingStatus)2;
    }
    return (StreamingStatus)0;
}
