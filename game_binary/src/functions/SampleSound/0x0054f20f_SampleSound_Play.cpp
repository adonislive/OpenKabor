#include "SoundAsset.h"

// 0x0054f20f SampleSound::Play (Mac WaveInstance::Play)
// member function: ECX=this (ESI), 1 stack param (options), RET 4
// callee-saved: ESI, EDI

// Function pointers in IAT (FF 15 [imm32] indirect call form)
extern "C" __declspec(dllimport) int __stdcall AIL_init_sample(int handle);                                            // 0x005e33a0
extern "C" __declspec(dllimport) int __stdcall AIL_set_named_sample_file(int handle, const char* ext, const void* data, int size, int flags); // 0x005e3390
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_loop_count(int handle, int count);                            // 0x005e3394
extern "C" __declspec(dllimport) void __stdcall AIL_start_sample(int handle);                                                // 0x005e3398

struct SoundControl {   // Mac's SoundControl: the Play parameter; on purpose here: AudioObject.h only declares it (no shared SoundControl header yet)
    float field_00;
    int   field_04;
    int   loopCount;
};

#include "SampleSound.h"

void SampleSound::Play(SoundControl* options)   // 0x0054f20f
{
    if (Handle != 0 && Asset != 0) {
        AIL_init_sample(Handle); // 0x005e33a0
        int type = Asset->GetType(); // 0x0054f95c
        int result;
        if (type == 2)
            result = AIL_set_named_sample_file(Handle, ".mp3", Asset->Buffer, Asset->BufferSize, 0);  // 0x005e3390; 0x00608c70
        else
            result = AIL_set_named_sample_file(Handle, ".wav", Asset->Buffer, Asset->BufferSize, 0);  // 0x005e3390; 0x00608c2c
        if (result != 0) {
            if (options != 0) {
                AdjustVolume(options->field_00, options->field_04);   // the slot 5 virtual call
                AIL_set_sample_loop_count(Handle, options->loopCount); // 0x005e3394
            }
            AIL_start_sample(Handle); // 0x005e3398
        }
    }
}
