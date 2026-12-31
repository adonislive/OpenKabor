#include "CDisplay.h"
#include "EQPlayer.h"

// 0x004cce44 EQ_Columns_ActivateSpecialMode
// PPC names it (ActivateSpecialMode__10EQ_ColumnsFi, the same signature); Mac has none. Ours was ProcessKeyCodeAndSetTimer. It
// plays a sound, sets ActiveSpecial to the special gem's code and SpecialEndTime to when it ends. Caller: ProcessMatches
// 0x004ccf42.



#include "EQ_Columns.h"
void EQ_Columns::ActivateSpecialMode(int keyCode)   // 0x004cce44
{
    int kc = 0x824;
    if(keyCode == kc) {
        if(ActiveSpecial == kc) return;
    }
    g_pSelf->PlaySoundA(0x70); // 0x0050c23e
    ActiveSpecial = keyCode;
    int t;
    switch(keyCode) {
    case 0x7E2: case 0x803:
        t = g_pDisplay->GameTimeMs + 24000;
        break;
    case 0x7E6:
        EventTime = g_pDisplay->GameTimeMs + 2000;
        t = g_pDisplay->GameTimeMs + 6000;
        break;
    case 0x806:
        t = g_pDisplay->GameTimeMs + 6000;
        break;
    case 0x82A:
        SpecialEndTime = 0;
        return;
    default:
        t = g_pDisplay->GameTimeMs + 12000;
        break;
    }
    SpecialEndTime = t;
}
