#include "EQ_Bag.h"
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "EQ_Requestor2.h"
#include "EQ_Requestor.h"
#include "EQ_TextIO.h"
#include "EQ_Book.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" int g_0x007d0254; // actionInProgress; C, decided for this address
// 0x005465aa CEverQuest::LMouseDown
// The sliders as fall-through else-ifs (no return per case), as the block before them already anchors first (its Ov feeders
// fall through, no return). Two separate Ov3 global-load calls give a size-neutral partial merge of the trailing call;jmp,
// anchored at the first feeder with a backward redirect (not a shared-variable over-merge).
#include "EQ_Overlay.h"
struct Ov2 {   // on purpose: the second link name of EQ_3DView::MouseDown 0x0043c895 (its fold-line definition and reason are in EQ_3DView/0x0043c895): one name lets c2 merge this call with the typed MouseDown call above it
    int MouseDown(int btn, short mx, short my);   // 0x0043c895
};
struct Ov3 {
    int MouseUp(short btn, short mx, short my);   // 0x0046a224's second function (defined in its file, fold line) -- the definer's short button
};

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" char g_0x00798570;   // g_isSwimming
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::LMouseDown(short mouseX, short mouseY)   // 0x005465aa
{
    int zero = 0;
    if (g_bNewUI != 0) {
        if (is_right_mouse_look_down != 0)   // 0x007985ea
            g_MouseForward = 1;   // 0x00798570
        return;
    }
    if (g_pCharCreateS != 0) {
        g_pCharCreateS->MouseDown = 1;
        if (g_pCharCreateS->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
            return;
    }
    if (g_pCharSelS != 0) {
        g_pRequestor2->MouseDown = 1;
        g_pCharSelS->MouseDown = 1;
        if (g_pRequestor2->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
            return;
        g_pCharSelS->MouseUp(0, mouseX, mouseY); // 0x0046a224
    } else {
        if (is_right_mouse_look_down != 0) {   // 0x007985ea
            g_MouseForward = 1;   // 0x00798570
            return;
        }
        if (g_pDisplay->is_3dON() == 0) // 0x004a3ca8
            return;
        if (g_ScreenMode == 3)
            return;
        if (g_pEQMain == 0)
            return;
        if (g_WaitingForServerAck != 0)
            return;
        if (g_pEQMain->CurrentScreen >= 8) {
            g_pEQMain->MouseIsDown = 1;
            g_pEQMain->MouseUp(0, mouseX, mouseY); // 0x0046a224
        } else if (g_ScreenMode != 1) {
            if (g_pRequestor != 0 && g_pRequestor->Active != 0) {
                g_pRequestor->MouseDown = 1;
                if (g_pRequestor->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                    return;
            }
            if (g_pItemData->Active != 0)
                return;
            if (g_pHSlider2->Active != 0) {
                g_pHSlider2->MouseDown = 1;
                ((Ov3*)g_pHSlider2)->MouseUp(0, mouseX, mouseY); // 0x0046a224: on purpose Ov3's copy of EQ_Overlay::MouseUp, kept apart from LMouseUp's (see 0x0046a224)
            } else if (g_pHSlider->Active != 0) {
                goto B_hs;
            } else {
                if (g_pBag1 != 0 && g_pBag1->IsActive() != 0) { // 0x0049cdab
                    g_pBag1->MouseDown = 1;
                    if (g_pBag1->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pBag2 != 0 && g_pBag2->IsActive() != 0) { // 0x0049cdab
                    g_pBag2->MouseDown = 1;
                    if (g_pBag2->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pEQMain->SocialEditOpen == 0) {
                    g_pTextIO->MouseDown = 1;
                    if (g_pTextIO->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pEQMain->IsActive() != 0) { // 0x0049cdab
                    g_pEQMain->MouseIsDown = 1;
                    if (g_pEQMain->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_p3DView->IsActive() == 0) // 0x0049cdab
                    return;
                g_p3DView->MouseDown(0, mouseX, mouseY);   // 0x0043c895
            }
        } else {
            if (g_pRequestor != 0 && g_pRequestor->Active != 0) {
                g_pRequestor->MouseDown = 1;
                if (g_pRequestor->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                    return;
            }
            if (g_pItemData->Active != 0)
                return;
            if (g_pHSlider2->Active != 0) {
                g_pHSlider2->MouseDown = 1;
                ((Ov3*)g_pHSlider2)->MouseUp(0, mouseX, mouseY); // 0x0046a224: on purpose Ov3's copy of EQ_Overlay::MouseUp, kept apart from LMouseUp's (see 0x0046a224)
            } else if (g_pHSlider->Active != 0) {
            B_hs:
                g_pHSlider->MouseDown = 1;
                ((Ov3*)g_pHSlider)->MouseUp(0, mouseX, mouseY); // 0x0046a224: on purpose Ov3's copy of EQ_Overlay::MouseUp, kept apart from LMouseUp's (see 0x0046a224)
            } else {
                if (g_pBag1 != 0 && g_pBag1->IsActive() != 0) { // 0x0049cdab
                    g_pBag1->MouseDown = 1;
                    if (g_pBag1->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pBag2 != 0 && g_pBag2->IsActive() != 0) { // 0x0049cdab
                    g_pBag2->MouseDown = 1;
                    if (g_pBag2->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pBook != 0 && g_pBook->Active != 0) {
                    g_pBook->MouseDown = 1;
                    if (g_pBook->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pEQMain->SocialEditOpen == 0) {
                    g_pTextIO->MouseDown = 1;
                    if (g_pTextIO->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_pEQMain != 0 && g_pEQMain->IsActive() != 0) { // 0x0049cdab
                    g_pEQMain->MouseIsDown = 1;
                    if (g_pEQMain->MouseUp(0, mouseX, mouseY) != 0) // 0x0046a224
                        return;
                }
                if (g_p3DView->IsActive() == 0) // 0x0049cdab
                    return;
                ((Ov2*)g_p3DView)->MouseDown(0, mouseX, mouseY); // 0x0043c895: on purpose Ov2's copy of EQ_3DView::MouseDown, kept apart from the typed call above (see 0x0043c895)
            }
        }
    }
}
