// 0x0054f09f SampleSound::~SampleSound
extern "C" __declspec(dllimport) void __stdcall AIL_release_sample_handle(int); // 0x005e3330 (was AIL_release_sample_handle: __imp__AIL_release_sample_handle@4, not in mss32.lib)

#include "SampleSound.h"   // on the header class (0x0054f09f)
// 0x0054f09f
SampleSound::~SampleSound()   // the compiler stores the vtable (0x005e8e24) and calls ~AudioObject 0x0054f004
{
    if (Handle) {
        AIL_release_sample_handle(Handle); // 0x005e3330
    }
}
