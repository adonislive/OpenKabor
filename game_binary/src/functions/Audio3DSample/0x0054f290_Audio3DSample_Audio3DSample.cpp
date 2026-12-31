// 0x0054f290 Audio3DSample::Audio3DSample

extern "C" __declspec(dllimport) int __stdcall AIL_allocate_3D_sample_handle(int);   // 0x005e338c IAT
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 IAT (GetTickCount)

#include "SoundManager.h"
#include "Audio3DSample.h"
// The compiler calls AudioObject 0x0054efc2 and stores the vtable (0x005e8e48).
// 0x0054f290
Audio3DSample::Audio3DSample(SoundManager* manager)
    : AudioObject(manager)
{
    Next = 0;   // again, after AudioObject's ctor
    Handle = 0;
    int provider = Manager->Provider3D;
    if (provider) {
        Handle = AIL_allocate_3D_sample_handle(provider); // 0x005e338c
    }
    CurrentVolume = 0.0f;
    TargetVolume = 0.0f;
    StartVolume = 0.0f;
    StartTime = GetTickCount(); // 0x005e3118
    FadeTime = 0;
}
