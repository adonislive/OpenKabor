// 0x0054f31c Audio3DSample::GuaranteeStopped (Mac Wave3dInstance::GuaranteeStopped)
// Source shape, as SampleSound::GuaranteeStopped 0x0054f119:
// dllimport makes c2 materialize the __imp__ slot into a register AT THE CALL,
// i.e. AFTER the arg push -> push [esi+0x18]; mov edi,[imp]; mov ebp,eax; call edi
extern "C" __declspec(dllimport) void          __stdcall AIL_end_3D_sample(int); // 0x005e3380 (was AIL_end_3D_sample: __imp__AIL_end_3D_sample@4, not in mss32.lib)
extern "C" __declspec(dllimport) int           __stdcall AIL_3D_sample_status(int); // 0x005e3384 (was AIL_3D_sample_status: __imp__AIL_3D_sample_status@4, not in mss32.lib)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
extern "C" __declspec(dllimport) void          __stdcall Sleep(unsigned long);

#include "Audio3DSample.h"

// 0x0054f31c
void Audio3DSample::GuaranteeStopped()   // was void AudioObject::StopAudioSample(): ends the sample and waits up to 3000 ms for Miles to say so
{
    if (Handle) {
        AIL_end_3D_sample(Handle); // 0x005e3380
        unsigned long start = GetTickCount();
        while (AIL_3D_sample_status(Handle) != 2) { // 0x005e3384
            if (GetTickCount() - start > 3000)
                return;
            Sleep(1);
        }
    }
}

