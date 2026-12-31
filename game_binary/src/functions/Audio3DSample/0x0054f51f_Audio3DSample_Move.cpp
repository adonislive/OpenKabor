// 0x0054f51f Audio3DSample::Move -> AIL_set_3D_position 0x005e33d4
extern "C" __declspec(dllimport) int __stdcall AIL_set_3D_position(int handle, float x, float y, float z); // 0x005e33d4 AIL_set_3D_position

#include "Audio3DSample.h"

// 0x0054f51f
void Audio3DSample::Move(float x, float y, float z)   // was void SoundManager::play3DSoundSample_helper(float, float, float): the sample's position
{
    if (Handle != 0) {
        AIL_set_3D_position(Handle, x, y, z); // 0x005e33d4
    }
}
