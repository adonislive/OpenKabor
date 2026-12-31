extern int g_0x00602850[];  // tint table, 4-byte entries (was spelled as its first element -- X3)

// 0x004a0015 CDisplay_SetFHEB_Color
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

#pragma optimize("y", off)
// 0x004a0015
int CDisplay::SetFHEB_Color(EQPlayer* entity, unsigned int ci, char at)
{
    if (!entity)
        goto fail;
    {
        unsigned char c = (unsigned char)ci;
        if (c >= 0x18 && at != 1)
            goto fail;
        if (at != 1) {
            int hi;
            entity->GetAllowedHairColorIndexRange(-1, (int*)&ci, &hi); // 0x00520863
            if ((int)(unsigned int)c < (int)ci)
                goto fail;
            if ((int)(unsigned int)c > hi)
                goto fail;
        }
        if (at == 4) {
            int dag = (int)entity->ActorInfo->DagBeardPoint;
            entity->BeardColor = c;
            if (dag)
                return SetDagSpriteTint(dag, (char*)(c * 4 + (int)g_0x00602850));
        } else if (at == 1) {
            char bf = entity->GetBaseFaceNbr(-1, 0); // 0x005203e6
            char r = bf + c * 10;
            at = r;
            return SetFHEB(entity, at, 1);
        } else {
            int dag = (int)entity->ActorInfo->DagHairPoint;
            entity->HairColor = c;
            if (dag)
                return SetDagSpriteTint(dag, (char*)(c * 4 + (int)g_0x00602850));
        }
    }
fail:
    return 0;
}
#pragma optimize("", on)
