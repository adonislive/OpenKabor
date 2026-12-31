#include "EQ_Bag.h"
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "EQ_TextIO.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
// 0x0054699d CEverQuest::RMouseDown

#include "EQ_Main.h"
extern "C" unsigned char g_0x008092d8; // is_new_ui

#include "EQ_Overlay.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::RMouseDown(short mouseX, short mouseY)   // 0x0054699d
{
    int zero = 0;
    if (g_pCharSelS != (EQ_CharSelS*)zero) return;
    if (g_pCharCreateS != (EQ_CharCreateS*)zero) return;
    if (!g_pDisplay->is_3dON()) return; // 0x004a3ca8
    if (is_right_mouse_look_down != (char)zero) return;   // 0x007985ea
    if (g_ScreenMode == 3) goto cursor_reset;
    if (g_bNewUI != (char)zero) goto display_clear;

    if (g_pEQMain == 0) return;

    g_pEQMain->MouseIsDown = 1;
    g_pBag1->MouseDown = 1;
    g_pBag2->MouseDown = 1;

    if (g_pEQMain->CurrentScreen >= 8) {
        g_pEQMain->MouseUp(1, mouseX, mouseY); // 0x0046a224
        return;
    }

    if (g_pItemData->Active != zero) return;
    if (g_pHSlider2->Active != zero) return;
    if (g_pHSlider->Active != zero) return;

    if (g_pBag1 != 0
        && g_pBag1->IsActive() != 0) { // 0x0049cdab
        g_pBag1->MouseDown = 1;
        if (g_pBag1->MouseUp(1, mouseX, mouseY) != 0) return; // 0x0046a224
    }

    if (g_pBag2 != 0
        && g_pBag2->IsActive() != 0) { // 0x0049cdab
        g_pBag2->MouseDown = 1;
        if (g_pBag2->MouseUp(1, mouseX, mouseY) != 0) return; // 0x0046a224
    }

    if (g_pTextIO->IsActive() != 0) { // 0x0049cdab
        g_pTextIO->MouseDown = 1;
        if (g_pTextIO->MouseUp(1, mouseX, mouseY) != 0) return; // 0x0046a224
    }

    if (g_pEQMain->IsActive() != 0) { // 0x0049cdab
        if (g_pEQMain->MouseUp(1, mouseX, mouseY) != 0) return; // 0x0046a224
    }

    if (g_pEQMain->CurrentScreen < 5) {
        if (g_p3DView->IsActive() != 0) { // 0x0049cdab
            if (g_p3DView->MouseDown(1, mouseX, mouseY) != 0) return;   // 0x0043c895
        }
    }

display_clear:
    g_pDisplay->CursorHasHotButton = 0;

cursor_reset:
    is_right_mouse_look_down = g_MouseLookEnabled;   // 0x007985ea; 0x00798571
}
