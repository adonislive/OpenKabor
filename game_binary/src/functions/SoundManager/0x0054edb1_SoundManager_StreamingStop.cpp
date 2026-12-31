// 0x0054edb1 SoundManager::StreamingStop (MMOBUGS): it closes the stream
extern "C" __declspec(dllimport) void __stdcall AIL_close_stream(void*); // 0x005e33c0 AIL_close_stream
#include "SoundManager.h"
void SoundManager::StreamingStop()   // 0x0054edb1
{
    int h = StreamHandle;
    if (h) {
        AIL_close_stream((void*)h); // 0x005e33c0
        StreamHandle = 0;
    }
}
