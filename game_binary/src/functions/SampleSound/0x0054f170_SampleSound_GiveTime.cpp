// 0x0054f170 SampleSound::GiveTime (Mac WaveInstance::GiveTime; our earlier label updateSampleVolume)
// SampleSound::GiveTime (slot 3): member function, ECX=this, no stack params, RET 0

extern "C" {
    __declspec(dllimport) int __stdcall AIL_sample_status(int);  // 0x005e33a4 _AIL_sample_status@4
    __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount
    __declspec(dllimport) void __stdcall AIL_set_sample_volume_levels(int, float, float);  // 0x005e33a8 _AIL_set_sample_volume_levels@12
    __declspec(dllimport) void __stdcall AIL_end_sample(int);  // 0x005e339c _AIL_end_sample@4
    __declspec(dllimport) void __stdcall AIL_init_sample(int);  // 0x005e33a0 _AIL_init_sample@4
}

#include "SampleSound.h"

// 0x0054f170
bool SampleSound::GiveTime()
{
    if (Handle != 0 &&
        AIL_sample_status(Handle) == 4) { // 0x005e33a4
        if (TargetVolume != CurrentVolume) {
            int now = (int)GetTickCount(); // 0x005e3118
            if (now >= FadeTime + StartTime) {
                CurrentVolume = TargetVolume;
            } else {
                CurrentVolume = (TargetVolume - StartVolume) * (float)(now - StartTime) / FadeTime + StartVolume;
            }
            AIL_set_sample_volume_levels(Handle, CurrentVolume, CurrentVolume); // 0x005e33a8
        } else {
            if (CurrentVolume == 0.0f) {
                AIL_end_sample(Handle); // 0x005e339c
                AIL_init_sample(Handle); // 0x005e33a0
            }
        }
        return 1;
    }
    return 0;
}
