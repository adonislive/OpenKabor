// 0x0049f915 CDisplay::SetFHEB(EQPlayer*, unsigned char, unsigned char)
// thiscall, RET 0xc (3 stack params), this=EDI

#include "CDisplay.h"

class EQPlayer;

struct Sub17c_fheb {
    char pad_000[0x3b0];
    char m_3b0;          // 0x3b0
};


#include "EQPlayer.h"
#include "EQPMInfo.h"



#pragma optimize("y", off)
// 0x0049f915 CDisplay::SetFHEB
// 0x0049f915
int CDisplay::SetFHEB(EQPlayer* entity, unsigned char val, unsigned char type)
{
    if (type == 1) {
        if (g_pDisplay->SwapFace(entity, val, entity->Face) == 0) // 0x004a0e67
            return 0;
        Sub17c_fheb* p = ((Sub17c_fheb*)entity->ActorInfo->Prototype);
        if (p == 0 || p->m_3b0 != 1)
            goto t1end;
        {
            unsigned char c = entity->EyeColor1;
            if (c == 0xff || c == 0) {
                entity->EyeColor1 = 1;
                entity->EyeColor2 = 1;
            } else {
                entity->EyeColor2 = c;
            }
            SetEyeMaterial(entity, 1, entity->EyeColor2); // 0x004a0792
        }
    t1end:
        return 1;
    } else if (type == 2) {
        if (g_pDisplay->SetHairOrBeard(entity, val + 0x3e8)) { // 0x0049f884
            entity->HairStyle = val;
            return 1;
        }
        entity->HairStyle = 0xff;
        entity->HairColor = 0xff;
        return 0;
    } else if (type == 3) {
        if (g_pDisplay->SetEyeMaterial(entity, 1, val) == 0) // 0x004a0792
            return 0;
        g_pDisplay->SetEyeMaterial(entity, 0, val); // 0x004a0792
        return 1;
    } else {
        if (g_pDisplay->SetHairOrBeard(entity, val + 0x7d0)) { // 0x0049f884
            entity->BeardStyle = val;
            return 1;
        }
        entity->BeardStyle = 0xff;
        entity->BeardColor = 0xff;
        return 0;
    }
}
#pragma optimize("", on)
