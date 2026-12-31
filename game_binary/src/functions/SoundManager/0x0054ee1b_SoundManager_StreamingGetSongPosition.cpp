
// 0x0054ee1b SoundManager::StreamingGetSongPosition (MMOBUGS; our earlier name getStreamPosition): the stream's position, in ms
// EBP frame, member function, calls _AIL_stream_ms_position@12 via import

extern "C" __declspec(dllimport) void __stdcall AIL_stream_ms_position(void*, int*, int*);  // 0x005e33b8 _AIL_stream_ms_position@12

#include "SoundManager.h"
// 0x0054ee1b
int SoundManager::StreamingGetSongPosition()   // 0x0054ee1b (ms)
{
    if (StreamHandle) {
        int samples;
        int ms;
        AIL_stream_ms_position((void*)StreamHandle, &samples, &ms); // 0x005e33b8
        return ms;
    }
    return 0;
}
