#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQMisc.h"   // g_DuckedUnderCeiling, g_DuckedUnderCeilingTime
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
// 0x0050453a CDisplay::CanIFitHere
#include "CDisplay.h"

#include "EQPMInfo.h"


// 0x0050453a
unsigned char CDisplay::CanIFitHere(EQPlayer* entity, float posY, float posX, float posZ)
{
    int zero = 0;
    EQPlayer* ent = entity;
    if ((int)entity != (int)g_pControlledPlayer)
        return 1;

    float floorH = (this->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)((int)entity, posY, posX, posZ - 0.5f, zero);   // 0x004b3a84 (definer takes int worldY, char); 0x005e60ec
    if (floorH == (-1.0e+27f))   // 0x005e76f4
        return 0;

    posZ = (float)(double)GetCeilingHeight(posY, posX, posZ, 0.5f); // 0x004b3b8a; 0x005e60ec
    ent->ActorInfo->ZCeiling = posZ;
    if (posZ == -1e+27f)
        return 0;

    posY = floorH + ent->ModelHeightOffset;

    if (ent->StandingState == 0x6f) {
        posX = ent->ModelHeightOffset;
    } else if (ent->Race == RACE_HORSE && (int)ent->ActorInfo->Rider != 0) {
        { float tm = ent->ModelHeightOffset; tm *= 3.0f; posX = tm; }   // 0x005e8594
    } else {
        if (ent->FitHeight > 0.0f) {   // 0x005e6f4c
            posX = ent->FitHeight;
        } else {
            posX = ent->ModelHeightOffset + ent->ModelHeightOffset;
        }
    }

    { float t = posX; t += floorH; t += 0.5f; if (t >= posZ) {   // 0x005e60ec
        g_DuckedUnderCeiling = 1;   // 0x00798572
        g_DuckedUnderCeilingTime = g_pDisplay->GameTimeMs + 0x7d0;   // 0x00798574
        goto ret0;
    }}
    if (g_DuckedUnderCeiling != 0) {   // 0x00798572
        if (g_pDisplay->GameTimeMs > (unsigned int)g_DuckedUnderCeilingTime) {   // 0x00798574
            { float t2 = posY; t2 += ent->ModelHeightOffset; t2 += 0.5f; if (t2 < posZ) {   // 0x005e60ec
                g_DuckedUnderCeiling = (char)zero;   // 0x00798572
                g_DuckedUnderCeilingTime = zero;   // 0x00798574
                ent->ChangeStance(0x64); // 0x0050be3c
            }}
        }
    }
    if (posZ - floorH < posX)
        goto ret0;
    return 1;
ret0:
    return 0;
}
