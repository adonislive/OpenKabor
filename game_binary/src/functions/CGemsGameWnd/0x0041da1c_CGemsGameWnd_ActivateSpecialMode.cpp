#include "CDisplay.h"
#include "CGemsGameWnd.h"
#include "EQPlayer.h"

// 0x0041da1c CGemsGameWnd_ActivateSpecialMode
// PPC (ActivateSpecialMode__12CGemsGameWndFi) and MMOBUGS's list (EQClasses.h:1987); Mac has no such name. Ours:
// ProcessSpecialGemEffect. It plays the special sound (EQPlayer::PlaySoundA 0x0050c23e) and starts special gem n's mode and
// its timer (0x26 is not restarted while it is active). Caller: ProcessMatches 0x0041dee4.



void CGemsGameWnd::ActivateSpecialMode(int gemType)   // 0x0041da1c
{
    if (gemType == 0x26 && ActiveSpecial == gemType)
        return;

    g_pSelf->PlaySoundA(0x70); // 0x0050c23e
    ActiveSpecial = gemType;

    switch (gemType) {
    case 103:
        SpecialEndTime = 0;
        return;
    case 150:
    case 153:
        SpecialEndTime = g_pDisplay->GameTimeMs + 0x5DC0;
        break;
    case 21:
        EventTime = g_pDisplay->GameTimeMs + 0x7D0;
        // fall through
    case 4:
        SpecialEndTime = g_pDisplay->GameTimeMs + 0x1770;
        break;
    default:
        SpecialEndTime = g_pDisplay->GameTimeMs + 0x2EE0;
        break;
    }
}
