#include "CSkillsSelectWnd.h"
#include "CCursorAttachment.h"
#include "CXWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CActionsWnd.h"
#include "CButtonWnd.h"
// 0x0040362b CActionsWnd_AbilitiesPageWndNotification
// member fn, ECX=this, args (CXWnd* sourceWindow, unsigned int notType, void* notData), RET 0xC, returns int
// Modeled on solved twin 0x00403a68 CActionsWnd_SocialsPageWndNotification.

#include "CListWnd.h"
extern "C" short g_0x007d026c[6];  // ability skill array



#include "EQ_Character.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_AbilityList


#pragma optimize("y", off)
int CActionsWnd::AbilitiesPageWndNotification(CXWnd* sourceWindow, unsigned int notType, void* notData)   // 0x0040362b
{
    int i;
    CListWnd* list = g_pSkillsSelectWnd->SkillSelectorList;
    int result = -1;
    if (sourceWindow == list && notType == 1) {
        if (SelectedAbility != -1) {
            AAP_AbilityButton[SelectedAbility]->SetWindowTextA(list->GetItemText((int)notData, 0));
            g_AbilityList[SelectedAbility] = (short)list->GetItemData((int)notData);
            g_pEverQuest->saveCustom(); // 0x00548348
        }
        g_pSkillsSelectWnd->Deactivate();
        SelectedAbility = -1;
        result = 0;
    } else {
        for (i = 0; i < 6; i++) {
            if (sourceWindow == AAP_AbilityButton[i]) {
                if (notType == 1) {
                    if (g_AbilityList[i] == -1) {
                        g_pSkillsSelectWnd->Activate();
                        SelectedAbility = i;
                    } else {
                        g_pCharInfo->UseSkill(
                            (unsigned char)g_AbilityList[i], g_pTarget);
                    }
                } else if (notType == 3) {
                    g_pSkillsSelectWnd->Activate();
                    SelectedAbility = i;
                } else if (notType == 0x16) {
                    if (g_pCursorAttachment->IsOkToActivate(6)) { // 0x00419444
                        g_pCursorAttachment->Activate(0, 6, i, result);
                    }
                }
                result = 0;
                break;
            }
        }
    }
    return result;
}
