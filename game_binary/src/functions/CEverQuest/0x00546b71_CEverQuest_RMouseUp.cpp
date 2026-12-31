#include "EQ_Bag.h"
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "EQ_TextIO.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "CCharacterCreation.h"
#include "CCharacterSelect.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern int g_0x0079862c; // best guess: EQ_MOUSE_TIMER_RIGHT_CLICK
extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" char g_0x00798570;  // flag
#include "EQ_Main.h"

void __cdecl centerMouseInViewport();   // definer's C++ declaration; 0x0055b722

#include "EQ_Overlay.h"
struct EQ_3DView_R2 {
    int MouseUp(short btn, short x, short y);   // 0x0043c8af's second function (defined in its file, fold line) -- the definer's short button
};
#include "CEverQuest.h"

#include "EQMisc.h"   // g_ScreenMode
// 0x00546b71 CEverQuest::RMouseUp
void CEverQuest::RMouseUp(short mouseX, short mouseY)   // 0x00546b71
{
    int zero = 0;

    if (!g_pDisplay->is_3dON()) return; // 0x004a3ca8

    if (g_bNewUI != (char)zero) {
        g_MouseForward = (char)zero;   // 0x00798570
        if (g_ScreenMode == 3) {
            if (is_right_mouse_look_down != (char)zero) is_right_mouse_look_down = (char)zero;   // 0x007985ea
            goto LAB_center;
        }
        if (is_right_mouse_look_down != (char)zero) {   // 0x007985ea
            is_right_mouse_look_down = (char)zero;   // 0x007985ea
            if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x0079862c) > 0x1f4)
                goto LAB_center;
        }
        if ((int)g_pCharacterSelect != zero) {
            if (g_pCharacterSelect->Activated != (char)zero) return;
            if (g_pCharacterCreation->IsInitialized != (char)zero) return;   // 0x0063d63c
        }
        {
            int entity = (int)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
            if (entity != zero) RightClickedOnPlayer((EQPlayer*)entity);
        }
        return;
    }

    if (g_pCharSelS != (EQ_CharSelS*)zero) return;
    if (g_pCharCreateS != (EQ_CharCreateS*)zero) return;
    g_MouseForward = (char)zero;   // 0x00798570
    if (g_ScreenMode == 3) {
        if (is_right_mouse_look_down != (char)zero) is_right_mouse_look_down = (char)zero;   // 0x007985ea
        goto LAB_center;
    }
    if (g_pEQMain == (EQ_Main*)zero) return;

    g_pTextIO->MouseDown = zero;
    g_pTextIO->PressedButton = -1;
    g_pTextIO->Unknown1E4 = -1;
    g_pTextIO->Unknown1E6 = (short)zero;
    g_pBag1->MouseDown = zero;
    g_pBag2->MouseDown = zero;
    g_pEQMain->MouseIsDown = zero;
    g_pEQMain->ReleasedAction = g_pEQMain->PressedAction;
    g_pEQMain->PressedAction = -1;
    g_pEQMain->LastActionCode = -1;
    g_pDisplay->CursorHasHotButton = (char)zero;

    if (is_right_mouse_look_down != (char)zero) {   // 0x007985ea
        is_right_mouse_look_down = (char)zero;   // 0x007985ea
        if (g_pItemData != (EQ_ItemData*)zero) {
            g_pItemData->ItemSlot = -1;
            if (g_pItemData != (EQ_ItemData*)zero && g_pItemData->Active != zero) {
                g_pItemData->Unknown09C = zero;
                g_pItemData->Deactivate();
                g_pTextIO->NeedsRedraw = 1;
            }
        }
        if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x0079862c) > 0x1f4) {
LAB_center:
            centerMouseInViewport();   // 0x0055b722
            return;
        }
        if (g_pEQMain->CurrentScreen < 5) {
            g_p3DView->MouseUp(1, mouseX, mouseY);   // 0x0043c8af
        }
        return;
    }

    if (g_pItemData != (EQ_ItemData*)zero) {
        g_pItemData->ItemSlot = -1;
        if (g_pItemData != (EQ_ItemData*)zero && g_pItemData->Active != zero) {
            g_pItemData->Unknown09C = zero;
            g_pItemData->Deactivate();
            g_pTextIO->NeedsRedraw = 1;
            return;
        }
    }

    if (g_pHSlider2->Active != zero) return;
    if (g_pHSlider->Active != zero) return;
    if (g_pEQMain->CurrentScreen >= 8) {
        g_pEQMain->MouseUp(1, mouseX, mouseY); // 0x0046a224
        return;
    }

    if (g_pBag2->IsActive() != zero) { // 0x0049cdab
        if (g_pBag2->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
    }
    if (g_pBag1->IsActive() != zero) { // 0x0049cdab
        if (g_pBag1->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
    }

    if (g_ScreenMode == 2) {
        if (g_pTextIO->Active != zero) {
            if (g_pTextIO->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
        }
        if (g_pEQMain->IsActive() != zero) { // 0x0049cdab
            if (g_pEQMain->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
        }
        if (g_pEQMain->CurrentScreen < 5) {
            if (g_p3DView->IsActive() != zero) { // 0x0049cdab
                ((EQ_3DView_R2*)g_p3DView)->MouseUp(1, mouseX, mouseY);   // 0x0043c8af: kept on its stand-in (Not fixed #40 -- one name at both identical tails lets c2 merge them, 974 -> 855 B)
            }
        }
        return;
    }

    if (g_pTextIO->Active != zero) {
        if (g_pTextIO->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
    }
    if (g_pEQMain->IsActive() != zero) { // 0x0049cdab
        if (g_pEQMain->MouseUp(1, mouseX, mouseY) != zero) return; // 0x0046a224
    }
    if (g_pEQMain->CurrentScreen < 5) {
        if (g_p3DView->IsActive() != zero) { // 0x0049cdab
            g_p3DView->MouseUp(1, mouseX, mouseY);   // 0x0043c8af
        }
    }
}
