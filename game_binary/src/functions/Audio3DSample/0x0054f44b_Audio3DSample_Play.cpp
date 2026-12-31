#include "SoundAsset.h"
// 0x0054f44b Audio3DSample::Play
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_file(int handle, const void* data); // 0x005e3364 AIL_set_3D_sample_file
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_distances(int handle, float a, float b); // 0x005e3368 AIL_set_3D_sample_distances
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_loop_count(int handle, int loopCount); // 0x005e336c AIL_set_3D_sample_loop_count
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_effects_level(int handle, float lvl); // 0x005e3370 AIL_set_3D_sample_effects_level
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_position(int handle, float x, float y, float z); // 0x005e33d4 AIL_set_3D_position
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_velocity_vector(int handle, float x, float y, float z); // 0x005e33ac AIL_set_3D_velocity_vector
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_sample_volume(int handle, float volume); // 0x005e337c AIL_set_3D_sample_volume
extern "C" __declspec(dllimport) int __stdcall AIL_start_3D_sample(int handle); // 0x005e3378 AIL_start_3D_sample

struct SoundControl {   // Mac's SoundControl: the Play parameter; on purpose here: AudioObject.h only declares it
    float field_00;
    int   field_04;
    int   loopCount;
    char  pad_0c[4];
    float posX;
    float posY;
    float posZ;
    float distance1;
    float distance2;
    float effectsLevel;
};

#include "Audio3DSample.h"

// 0x0054f44b
void Audio3DSample::Play(SoundControl* soundOptions)
{
    if (Handle != 0 && Asset != 0) {
        if (AIL_set_3D_sample_file(Handle, Asset->Buffer) != 0) { // 0x005e3364
            if (soundOptions != 0) {
                AIL_set_3D_sample_distances(Handle, soundOptions->distance2, soundOptions->distance1); // 0x005e3368
                AIL_set_3D_sample_loop_count(Handle, soundOptions->loopCount); // 0x005e336c
                AIL_set_3D_sample_effects_level(Handle, soundOptions->effectsLevel); // 0x005e3370
                AIL_set_3D_position(Handle, soundOptions->posX, soundOptions->posY, soundOptions->posZ); // 0x005e33d4
                AIL_set_3D_velocity_vector(Handle, 0.0f, 0.0f, 0.0f); // 0x005e33ac
                AIL_set_3D_sample_volume(Handle, 0.0f); // 0x005e337c
                AdjustVolume(soundOptions->field_00, soundOptions->field_04);   // the slot 5 virtual call
            }
            AIL_start_3D_sample(Handle); // 0x005e3378
        }
    }
}
