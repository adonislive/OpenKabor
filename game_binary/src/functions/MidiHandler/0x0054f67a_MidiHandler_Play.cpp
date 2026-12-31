// 0x0054f67a MidiHandler::Play (Mac MidiInstance::Play)
// Source shape: init_ok inline (a direct call as the condition)
// volume scale is 127.0f (original constant at 0x005e8df8), not
// 100.0f.
extern "C" {
    __declspec(dllimport) int __stdcall AIL_allocate_sequence_handle(void*); // 0x005e3340 AIL_allocate_sequence_handle
    __declspec(dllimport) int __stdcall AIL_init_sequence(int seq, void* drv, int p3); // 0x005e3344 AIL_init_sequence
    __declspec(dllimport) int __stdcall AIL_set_sequence_loop_count(int seq, int cb); // 0x005e3348 AIL_set_sequence_loop_count
    __declspec(dllimport) void __stdcall AIL_start_sequence(int seq); // 0x005e334c AIL_start_sequence
    __declspec(dllimport) void __stdcall AIL_set_sequence_volume(int seq, int vol, int ms); // 0x005e3350 AIL_set_sequence_volume
    __declspec(dllimport) void __stdcall AIL_release_sequence_handle(int seq); // 0x005e3360 AIL_release_sequence_handle
}

#include "SoundManager.h"
#include "SoundAsset.h"

typedef void (__stdcall *SetVol_t)(int seq, int vol, int ms);

struct SoundControl {   // Mac's SoundControl, the Play parameter; on purpose here: AudioObject.h only declares it (no shared SoundControl header yet)
    float m_0;
    int   m_4;
    int   m_8;
    int   m_c;
};

#include "MidiHandler.h"

void MidiHandler::Play(SoundControl* control)   // 0x0054f67a
{
    if (Handle == 0) {
        int* drv = (int*)Manager->XmidiDriver;
        if (drv != 0)
            Handle = AIL_allocate_sequence_handle(drv); // 0x005e3340
    }
    if (Handle == 0) return;
    if (Asset == 0) return;
    if (control != 0) {
        *(int*)&Volume = *(int*)&control->m_0;   // on purpose an int copy of the float
        if (AIL_init_sequence(Handle, Asset->Buffer, control->m_c)) { // 0x005e3344
            AIL_set_sequence_loop_count(Handle, control->m_8); // 0x005e3348
            SetVol_t setVol = AIL_set_sequence_volume; // 0x005e3350
            setVol(Handle, 0, 0);
            setVol(Handle, (int)(control->m_0 * 127.0f), control->m_4);
            goto epilogue;
        }
    } else {
        Volume = 1.0f;
        if (AIL_init_sequence(Handle, Asset->Buffer, 0)) { // 0x005e3344
            AIL_set_sequence_loop_count(Handle, 0); // 0x005e3348
            AIL_set_sequence_volume(Handle, 0x7f, 0); // 0x005e3350
            goto epilogue;
        }
    }
    AIL_release_sequence_handle(Handle); // 0x005e3360
    Handle = 0;
epilogue:
    if (Handle != 0)
        AIL_start_sequence(Handle); // 0x005e334c
}
