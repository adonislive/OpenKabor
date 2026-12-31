#include "EQGfx_Dx8.h"   // t3dBindParticleCloudSpawn

// 0x004b166d CDisplay_SpurtBloodOnDag
#include "CDisplay.h"
extern "C" char strings_BSPURTPCD[];   // 0x00605258
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// 0x004b166d
void CDisplay::SpurtBloodOnDag(void* targetObject)
{
    float position[3];
    float direction[3];
    float velocity[3];
    unsigned char color[4];

    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    direction[2] = 1.0f;

    if (BloodCloud == 0) {
        velocity[0] = 0.0f;
        color[0] = 0xFF;
        color[1] = 0xFF;
        velocity[1] = 0.0f;
        color[2] = 0xFF;
        memset(&color[3], 0, 1);
        velocity[2] = 0.0f;

        int particleResult = _imp__t3dGetPointerFromDictionary(World, strings_BSPURTPCD + 12);   // 0x007f9a24; 0x00605264

        if (particleResult != 0) {
            int cloud = _imp__t3dDefineParticleCloud(   // 0x007f97e0
                g_pDisplay->World,
                strings_BSPURTPCD,   // 0x00605258
                3, 0x401, 100, 1.0f,
                direction, 0, 0, 1, 500, 0, 0,
                velocity, 0.0f, 128.0f,   // 0x005e8500
                500, 5.0f, 5, 0.25f,   // 0x005e620c, 0x005e84d8
                color, particleResult);
            BloodCloud = cloud;
            if (cloud != 0) {
                *(int*)((char*)cloud + 0xc) |= 0x10;
            }
        }
    }

    if (BloodCloud != 0) {
        int handle = _imp__t3dCreateParticleCloud(   // 0x007f98cc
            g_pDisplay->World,
            BloodCloud, position, 0, 0);
        t3dBindParticleCloudSpawn(handle, (int)targetObject);   // 0x007f9894
    }
}
