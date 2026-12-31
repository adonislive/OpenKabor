#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CCastSpellWnd.h"
#include "CSpellBookWnd.h"

// 0x0043441f CSpellBookWnd_Activate

#include "CXWnd.h"
#include "EQ_Character.h"




#include "StringTable.h"


#include "CEverQuest.h"




#pragma optimize("y", on)

#include "EQMisc.h"   // _EverQuestinfo, g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
void CSpellBookWnd::Activate()   // 0x0043441f
{
    if (g_pCharInfo->IsSpellcaster() == 0) // 0x004b8ea1
        return;

    EQPlayer* ctrl = g_pControlledPlayer;
    if (ctrl != 0 && ctrl->MovementSpeed > 0.0f) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_YOU_MUST_BE_COMPLETELY_STOPPED_BEFORE, 0)); // 0x007f9490; 0x00550efe
        if (g_pCastSpellWnd != 0)
            g_pCastSpellWnd->SpellBookDeactivating(); // 0x0040ab09
        return;
    }

    char state = g_pSelf->StandingState;
    if (state == 0x69 || state == 0x73 || state == 0x66) {
        if (g_pCastSpellWnd != 0)
            g_pCastSpellWnd->SpellBookDeactivating(); // 0x0040ab09
        return;
    }

    if (state != 0x6e) {
        CachedSittingState = 0;
        g_pSelf->ChangeStance(0x6e); // 0x0050be3c
        if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
            g_EverQuestinfo.SetAutoAttack(0);
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_AUTO_ATTACK_IS_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        }
    } else {
        CachedSittingState = 1;
    }

    Init();   // 0x004343e7
    Show(1, 1); // 0x00572310
    Activated = 1;
    SetFocus(); // 0x00572290
}
#pragma optimize("y", on)
