// 0x0054f0bf SampleSound::AdjustVolume (Mac WaveInstance::AdjustVolume)
// the timestamp call is KERNEL32 GetTickCount (original IAT slot
// 0x005e3118), not Miles AIL_ms_count.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_volume_levels(int, float, float); // 0x005e33a8 (was AIL_set_sample_volume_levels: __imp__AIL_set_sample_volume_levels@12, not in mss32.lib)

#include "SampleSound.h"

// 0x0054f0bf
void SampleSound::AdjustVolume(float volume, int duration)   // 0x0054f0bf
{
    if (duration) {
        if (volume == TargetVolume) {
            return;
        }
    }
    if (Handle == 0) {
        return;
    }
    TargetVolume = volume;
    StartVolume = CurrentVolume;
    StartTime = GetTickCount();
    FadeTime = duration;
    if (duration <= 0) {
        CurrentVolume = TargetVolume;
    }
    AIL_set_sample_volume_levels(Handle, CurrentVolume, CurrentVolume); // 0x005e33a8
}
