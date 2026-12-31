#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine, t3dSetPointLightXYZ, t3dGetPointLightXYZ
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo

// 0x004b4a9e CDisplay_MoveLight
#include "CDisplay.h"

#include "EQPlayer.h"




#pragma optimize("y", off)

// 0x004b4a9e
void CDisplay::MoveLight(int lightId, float* entityPos)
{
    EQPlayer* self = g_pSelf;
    if (self != 0) {
        float maxDist = g_ZoneInfo.fogBaseEnd[0] - 100.0f;   // 0x00798918; 0x005e853c
        if (maxDist < 50.0f) {   // 0x005e76d8
            *(int*)&maxDist = 0x42480000;
        }

        float dist = g_pDisplay->SimpleDistance(entityPos[0], entityPos[1], entityPos[2], self->Y, self->X, self->Z, 1.0f); // 0x004b1e64
        if (dist <= maxDist) {
            float cosH = t3dFloatFastCosine(entityPos[3]);   // 0x007f9990
            cosH += cosH;

            float sinH = t3dFloatFastSine(entityPos[3]);   // 0x007f9994
            sinH += sinH;

            float curPos[3];
            float newPos[3];
            register float r = cosH + entityPos[0];
            newPos[0] = r;
            newPos[1] = sinH + entityPos[1];
            float z = entityPos[2];
            z += 4.0f;   // 0x005e44d8
            newPos[2] = z;

            t3dGetPointLightXYZ(lightId, curPos);   // 0x007f9a28

            float dist2 = g_pDisplay->SimpleDistance(curPos[0], curPos[1], curPos[2], newPos[0], newPos[1], newPos[2], 1.0f); // 0x004b1e64
            if (dist2 > 0.25f) {   // 0x005e620c
                t3dSetPointLightXYZ(World, lightId, newPos);   // 0x007f9b84
            }
        }
    }
}
