extern "C" __declspec(dllimport) void* __stdcall AIL_allocate_sample_handle(int); // 0x005e33b0 AIL_allocate_sample_handle
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount


// 0x0054f033 SampleSound::SampleSound (Mac WaveInstance::WaveInstance)
#include "SoundManager.h"
#include "SampleSound.h"   // on the header class SampleSound (the vtable it stores is SampleSound's)
// 0x0054f033
SampleSound::SampleSound(SoundManager* manager)   // the compiler calls AudioObject 0x0054efc2 and stores the vtable (0x005e8e24)
    : AudioObject(manager)
{
    Next = 0;   // again, after AudioObject's ctor
    Handle = 0;
    if (Manager->DigitalDriver != 0) {
        Handle = (int)AIL_allocate_sample_handle(Manager->DigitalDriver); // 0x005e33b0
    }
    CurrentVolume = 0.0f;
    TargetVolume = 0.0f;
    StartVolume = 0.0f;
    StartTime = GetTickCount(); // 0x005e3118
    FadeTime = 0;
}
