#include "CSkillsSelectWnd.h"
#include "CCursorAttachment.h"
#include "CXWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CActionsWnd.h"
#include "CButtonWnd.h"
// 0x00403829 CActionsWnd_CombatPageWndNotification
// Idiom from solved sibling 0x0040362b CActionsWnd_AbilitiesPageWndNotification:
// `result = 0;` is the LAST statement of every arm, and the found body lives INSIDE
// the search loop terminated by `break`.

#include "CListWnd.h"
extern "C" char g_0x007cd844;    // ranged attack ready
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)

int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration (was extern "C" void (int, int, int)) // 0x0054050c





#include "EQ_Character.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_SoundMixAhead


int CActionsWnd::CombatPageWndNotification(CXWnd* sourceWindow, unsigned int notType, void* notData)   // 0x00403829
{
    int result = -1;
    CSkillsSelectWnd* pssw = g_pSkillsSelectWnd;
    int i;
    CListWnd* list = pssw->SkillSelectorList;
    if (sourceWindow == list && notType == 1) {
        if (SelectedSkill != -1) {
            CombatButton[SelectedSkill]->SetWindowTextA(list->GetItemText((int)notData, 0));
            g_DoAbilityList[SelectedSkill - 2] = (short)list->GetItemData((int)notData);
            g_pEverQuest->saveCustom(); // 0x00548348
        }
        g_pSkillsSelectWnd->Deactivate();
        SelectedSkill = -1;
        result = 0;
    } else if (sourceWindow == CombatButton[0]) {
        if (notType == 1) {
            ExecuteCmd(8, 1, 0);   // 0x0054050c
        } else if (notType == 0x16) {
            if (g_pCursorAttachment->IsOkToActivate(7)) { // 0x00419444
                g_pCursorAttachment->Activate(0, 7, 0, -1);
            }
        }
        result = 0;
    } else if (sourceWindow == CombatButton[1]) {
        if (notType == 1) {
            if (g_PrimaryAttackReady != 0) {   // 0x007cd844
                g_PrimaryAttackReady = 0;   // 0x007cd844
                g_pSelf->DoAttack(0xb, 0, g_pTarget); // 0x0050a0f8
            }
        } else if (notType == 0x16) {
            if (g_pCursorAttachment->IsOkToActivate(7)) { // 0x00419444
                g_pCursorAttachment->Activate(0, 7, 1, -1);
            }
        }
        result = 0;
    } else {
        for (i = 2; i < 6; i++) {
            if (sourceWindow == CombatButton[i]) {
                if (notType == 1) {
                    if (g_DoAbilityList[i - 2] != -1) {
                        g_pCharInfo->UseSkill(
                            (unsigned char)g_DoAbilityList[i - 2], g_pTarget);
                    } else {
                        goto selskill;
                    }
                } else if (notType == 3) {
selskill:
                    pssw->Activate();
                    SelectedSkill = i;
                } else if (notType == 0x16) {
                    if (g_pCursorAttachment->IsOkToActivate(7)) { // 0x00419444
                        g_pCursorAttachment->Activate(0, 7, i, -1);
                    }
                }
                result = 0;
                break;
            }
        }
    }
    return result;
}
