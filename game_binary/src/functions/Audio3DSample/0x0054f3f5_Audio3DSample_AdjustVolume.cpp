// 0x0054f3f5 Audio3DSample::AdjustVolume
// Member function, ECX=this, RET 8: 2 stack args (float volume, int durMs).

extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_volume(int handle, float volume);  // 0x005e337c AIL_set_3D_sample_volume
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount

#include "Audio3DSample.h"

// 0x0054f3f5
void Audio3DSample::AdjustVolume(float volume, int durMs)
{
    if (durMs != 0) {
        if (volume == TargetVolume)
            return;
    }
    if (Handle == 0)
        return;
    TargetVolume = volume;
    StartVolume = CurrentVolume;
    StartTime = GetTickCount(); // 0x005e3118
    FadeTime = durMs;
    if (durMs <= 0)
        CurrentVolume = TargetVolume;
    AIL_set_3D_sample_volume(Handle, CurrentVolume); // 0x005e337c
}
