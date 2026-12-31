#include "CCastSpellWnd.h"
#include "EQMisc.h"   // g_HotkeyPage
#include "CHotButtonWnd.h"
#include "CXPoint.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
extern int g_0x00798624; // best guess: g_rightClickProcessed
#include "CActionsWnd.h"
#include "CAAWnd.h"
// 0x00420cc6 CHotButtonWnd_DoHotButtonRightClick



#include "CInvSlot.h"
#include "CInvSlotWnd.h"



#include "CSocialEditWnd.h"
void CHotButtonWnd::DoHotButtonRightClick(short buttonIndex)   // 0x00420cc6
{
    int absoluteIdx = (int)buttonIndex + (int)g_HotkeyPage * 10;   // 0x007f69f6
    char* slot = &g_HotButtonSlots[absoluteIdx * 4];   // 0x007f6862
    char hotButtonType = *slot;

    if (hotButtonType == 2) {
        g_pActionsWnd->SelectSkillForCombatBtn((int)*(short*)(slot + 2) + 2); // 0x0063d660; 0x00402fe8
    } else if (hotButtonType == 3) {
        g_pActionsWnd->SelectSkillForAbilityBtn((int)*(short*)(slot + 2)); // 0x0063d660; 0x00402f8c
    } else if (hotButtonType == 4) {
        short v = *(short*)(slot + 2);
        g_EditHotButtonId = v;   // 0x007f67fa
        if (v < 0x78) {
            g_pSocialEditWnd->Activate((int)v); // 0x0063d684; 0x00432e1f
        } else {
            g_pAAWnd->Activate(); // 0x0063d604; 0x00401db9
            g_pAAWnd->ShowAbility((int)g_EditHotButtonId - 0x78); // 0x007f67fa; 0x0063d604; 0x00402015
        }
    } else if (hotButtonType == 5) {
        CInvSlotWnd* slotWnd = InvSlot[buttonIndex];
        CInvSlot* invSlot = slotWnd->InvSlot;
        if (invSlot != 0) {
            CXRect* r = &slotWnd->GetClientRect();
            (invSlot->*(void (CInvSlot::*)(CXPoint))&CInvSlot::HandleRButtonUp)(CXPoint(r->left, r->top));   // 0x00422804 (definer takes int, int)
        }
    } else if (hotButtonType == 7 && g_0x00798624 == 0) {
        g_pCastSpellWnd->HandleSpellRightClick((int)*(short*)(slot + 2)); // 0x0063d648; 0x0040a5f5
    }
}
