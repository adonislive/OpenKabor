#include <stdlib.h>  // rand (the real C runtime header)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);

// 0x0054ffb8 SoundEmitter::ResetTimer (MMOBUGS)
#include "SoundEmitter.h"
void SoundEmitter::ResetTimer()   // 0x0054ffb8
{
    LastPlayTime = GetTickCount();
    Delay = MinDelay;
    if (MaxDelay > MinDelay) {
        Delay += rand() % (MaxDelay - MinDelay);  // 0x005c71c0
    }
}
