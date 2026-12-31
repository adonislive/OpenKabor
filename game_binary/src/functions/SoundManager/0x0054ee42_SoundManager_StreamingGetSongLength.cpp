extern "C" __declspec(dllimport) void __stdcall AIL_stream_ms_position(void*, int*, int*); // 0x005e33b8 (was AIL_stream_ms_position: __imp__AIL_stream_ms_position@12, not in mss32.lib)

// 0x0054ee42 SoundManager::StreamingGetSongLength (MMOBUGS; our earlier name GetStreamTotalDuration): the stream's length, in ms
#include "SoundManager.h"
// 0x0054ee42
int SoundManager::StreamingGetSongLength()   // 0x0054ee42 (ms)
{
    int total;
    int current;
    if (StreamHandle) {
        AIL_stream_ms_position((void*)StreamHandle, &total, &current); // 0x005e33b8
        return total;
    }
    return 0;
}
// was here: copies of Mp3Manager::GetSongLength (0x005502d0), GetSongPosition (0x005502d8) and Play (0x005501b8)
// with their stand-in declarations -- each function has its own source file (Mp3Manager/);
// the copies spelled 4 names no file defines and made 2 duplicate symbols (the copies of Play 0x005501b8 and GetSongLength 0x005502d0) (not-in-audit unit).
