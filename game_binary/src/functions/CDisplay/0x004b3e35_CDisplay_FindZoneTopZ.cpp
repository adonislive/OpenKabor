extern const float g_0x005e85f4;   // 0x005e85f4 .rdata 3000.0f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__t3dGetRegionFromWorldAndXYZ




#pragma optimize("y", off)

// 0x004b3e35
float CDisplay::FindZoneTopZ(float posX, float posY, float posZ)
{
    float pos[3];
    float invalidZ;
    float currentZ;

    int posZ_i = *(int*)&posZ;
    *(int*)&invalidZ = (int)0xEC4ECB8F;
    *(int*)&currentZ = posZ_i;

    unsigned char startEnv = GetEnvironment(posX, posY, posZ, (int*)0);
    if (startEnv != 0) {
        unsigned char curEnv = startEnv;
        while (curEnv == startEnv) {
            currentZ += 0.1f;
            pos[0] = posX;
            pos[1] = posY;
            pos[2] = currentZ;
            int region = _imp__t3dGetRegionFromWorldAndXYZ(World, pos);   // 0x007f9a2c
            if (region == 0) {
                return (-1.0e+27f);   // 0x005e76f4
            }
            if (currentZ - posZ > g_0x005e85f4) {
                return (-1.0e+27f);   // 0x005e76f4
            }
            curEnv = GetEnvironment(posX, posY, currentZ, (int*)0);
        }
        return currentZ - 0.1f;
    }
    return invalidZ;
}

#pragma optimize("y", on)
