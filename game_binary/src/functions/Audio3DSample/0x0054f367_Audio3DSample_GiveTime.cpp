
// 0x0054f367 Audio3DSample::GiveTime
extern "C" __declspec(dllimport) int __stdcall AIL_3D_sample_status(int handle); // 0x005e3384 AIL_3D_sample_status
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_volume(int handle, float volume); // 0x005e337c AIL_set_3D_sample_volume
extern "C" __declspec(dllimport) int __stdcall AIL_end_3D_sample(int handle); // 0x005e3380 AIL_end_3D_sample
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount

#include "Audio3DSample.h"

// 0x0054f367
bool Audio3DSample::GiveTime()
{
    if (Handle && AIL_3D_sample_status(Handle) == 4) { // 0x005e3384
        if (TargetVolume != CurrentVolume) {
            int currentTime = GetTickCount(); // 0x005e3118
            if (currentTime >= FadeTime + StartTime) {
                CurrentVolume = TargetVolume;
            } else {
                CurrentVolume = (TargetVolume - StartVolume) * (currentTime - StartTime) / FadeTime + StartVolume;
            }
            AIL_set_3D_sample_volume(Handle, CurrentVolume); // 0x005e337c
        } else if (CurrentVolume == 0.0f) {
            AIL_end_3D_sample(Handle); // 0x005e3380
        }
        return 1;
    }
    return 0;
}
