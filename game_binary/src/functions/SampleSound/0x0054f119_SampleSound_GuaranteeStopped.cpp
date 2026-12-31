// 0x0054f119 SampleSound::GuaranteeStopped (Mac WaveInstance::GuaranteeStopped); SampleSound::Move 0x0054f16d is folded on this file
// Source shape: the IAT targets are dllimport declarations, not C++ function-pointer locals.
// A fnptr local's decl is a STATEMENT -> `mov edi` emitted BEFORE the arg push.
// dllimport: c2 materializes the __imp__ slot into a register AT THE CALL, i.e.
// AFTER the arg push (cf. corpus twins: push arg / mov ecx,[global] / call).
extern "C" __declspec(dllimport) void          __stdcall AIL_end_sample(int); // 0x005e339c (was AIL_end_sample: __imp__AIL_end_sample@4, not in mss32.lib)
extern "C" __declspec(dllimport) void          __stdcall AIL_init_sample(int); // 0x005e33a0 (was AIL_init_sample: __imp__AIL_init_sample@4, not in mss32.lib)
extern "C" __declspec(dllimport) int           __stdcall AIL_sample_status(int); // 0x005e33a4 (was AIL_sample_status: __imp__AIL_sample_status@4, not in mss32.lib)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
extern "C" __declspec(dllimport) void          __stdcall Sleep(unsigned long);

#include "SampleSound.h"

void SampleSound::GuaranteeStopped()   // 0x0054f119
{
    if (Handle) {
        AIL_end_sample(Handle); // 0x005e339c
        AIL_init_sample(Handle); // 0x005e33a0
        unsigned long start = GetTickCount();
        while (AIL_sample_status(Handle) != 2) { // 0x005e33a4
            if (GetTickCount() - start > 3000)
                return;
            Sleep(1);
        }
    }
}

void SampleSound::Move(float, float, float) {}   // 0x0054f16d (ret 0Ch; was extern "C" __stdcall trailing_stub(int, int, int): the same 3 bytes; compiler_generated.txt fold line)
