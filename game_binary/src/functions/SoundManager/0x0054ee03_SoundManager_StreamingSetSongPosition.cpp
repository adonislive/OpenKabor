extern "C" {
    __declspec(dllimport) void __stdcall AIL_set_stream_ms_position(int stream, int ms);  // 0x005e33bc IAT: AIL_set_stream_ms_position
}


// 0x0054ee03 SoundManager::StreamingSetSongPosition (MMOBUGS; our earlier name setStreamPosition): the stream's position, in ms
#include "SoundManager.h"
// 0x0054ee03
void SoundManager::StreamingSetSongPosition(int pos)   // 0x0054ee03 (ms)
{
    if (StreamHandle != 0) {
        AIL_set_stream_ms_position(StreamHandle, pos); // 0x005e33bc
    }
}
