#include "EQPlayer.h"
extern const float g_0x005e44c0;   // 0x005e44c0 .rdata 140.0f (const: the binary holds it in .rdata; defined in CCharacterSelect_data.cpp)
#include "CDisplay.h"
// 0x0040f858 CCharacterSelect_SetLoadZonePlayerLocation
// Mac's, PPC's and MMOBUGS's list's name (__ZN16CCharacterSelect25SetLoadZonePlayerLocationEv,
// SetLoadZonePlayerLocation__16CCharacterSelectFv, EQClasses.h:1095); ours: SetCharacterPositionInSelectScreen. With
// LocationByClass set it calls SetLocationByClass(g_pSelf, 1, -1) 0x0040fa3a; else it sets the day period, the sun,
// the far plane and g_pSelf's position, which depends on IsEvil 0x0040f511. Callers: SelectCharacter 0x0040f56d and
// CCharacterCreation::UpdatePlayerFromNewPC 0x0040c19f.




// 0x0040f858 CCharacterSelect_SetLoadZonePlayerLocation
#include "CCharacterSelect.h"
void CCharacterSelect::SetLoadZonePlayerLocation()   // 0x0040f858
{
    if (LocationByClass != 0) {
        SetLocationByClass(g_pSelf, 1, -1);   // 0x0040fa3a (the class's own member)
        return;
    }

    g_pDisplay->SetDayPeriod(0x18);
    g_pDisplay->SetSunLight();

    EQPlayer* pSelf = g_pSelf;
    char isSpecial = (char)IsEvil(pSelf->Race, pSelf->Class, (short)pSelf->Deity);   // 0x0040f511

    if (isSpecial) {
        g_pDisplay->SetYon(400.0f);   // 0x005e44cc
        g_pSelf->Y = 0.0f;
        g_pSelf->X = -315.0f;  // 0x005e44c8
        g_pSelf->Z = 6.0f;  // 0x005e44c4
    } else {
        g_pDisplay->SetYon(g_0x005e44c0);
        g_pSelf->Y = 0.0f;
        g_pSelf->X = 0.0f;
        g_pSelf->Z = 7.0f;   // 0x005e44bc
    }
    g_pSelf->Heading = 0.0f;

    g_pDisplay->UpdatePlayerActor(g_pSelf);
}
