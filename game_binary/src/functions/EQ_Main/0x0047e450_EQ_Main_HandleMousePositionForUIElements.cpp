// 0x0047e450 EQ_Main_HandleMousePositionForUIElements
// Our code's name. Mac's and PPC's MouseMoveW(short, short) is kept as a note: W says nothing, and ours says what it does
// (it moves whichever window is being dragged, per screen resolution). The label had EQ::EQ_Main:: and a size note (757 bytes).
// s12d: the chain's element pointer is a PER-ELEMENT web (c1..c12) instead of one
//       12-def `currentUIElement` web.  Byte-neutral IL restructuring; flips the const-0
//       off EDX onto EDI (rig33 v1: 757B, const0=edi, hlim=edx, storeXedx=4, cmpMEMdx=1).


#include "EQ_Main.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
void EQ_Main::HandleMousePositionForUIElements(short mouseX, short mouseY)   // 0x0047e450
{
    int z;
    int screenModeOffset = 4;
    int width = g_mouse_screen_res_x;
    if (width == 800) {
        screenModeOffset = 2; z = 0;
    } else if (width == 1024) {
        screenModeOffset = 3; z = 0;
    } else if (width != 1280) {
        screenModeOffset = ((width != 1600) - 1 & 4) + 1; z = 0;
    } else {
        z = 0;
    }

    InitializeOverlayProperties_t *currentUIElement;
    InitializeOverlayProperties_t *targetUIElement;

    InitializeOverlayProperties_t *c1, *c2, *c3, *c4, *c5, *c6, *c7, *c8, *c9, *c10, *c11, *c12;
    c1 = &PlayerWin;
    c1->Changed = z;
    if (c1->IsMoving != z) {
        currentUIElement = c1;
        targetUIElement = &PlayerWinLayout[screenModeOffset];
        goto common;
    }
    c2 = &PartyWin;
    c2->Changed = z;
    if (c2->IsMoving != z) {
        currentUIElement = c2;
        targetUIElement = &PartyWinLayout[screenModeOffset];
        goto common;
    }
    c3 = &TargetWin;
    c3->Changed = z;
    if (c3->IsMoving != z) {
        currentUIElement = c3;
        targetUIElement = &TargetWinLayout[screenModeOffset];
        goto common;
    }
    c4 = &SpellsWin;
    c4->Changed = z;
    if (c4->IsMoving != z) {
        currentUIElement = c4;
        targetUIElement = &SpellsWinLayout[screenModeOffset];
        goto common;
    }
    c5 = &HotButtonWin;
    c5->Changed = z;
    if (c5->IsMoving != z) {
        currentUIElement = c5;
        targetUIElement = &HotButtonWinLayout[screenModeOffset];
        goto common;
    }
    c6 = &AffectWin;
    c6->Changed = z;
    if (c6->IsMoving != z) {
        currentUIElement = c6;
        targetUIElement = &AffectWinLayout[screenModeOffset];
        goto common;
    }
    c7 = c6;
    c7->Changed = z;
    if (c7->IsResizing != z) {
        currentUIElement = c7;
        targetUIElement = &AffectWinLayout[screenModeOffset];
        goto common;
    }
    c8 = &MainMenuWin;
    c8->Changed = z;
    if (c8->IsMoving != z) {
        currentUIElement = c8;
        targetUIElement = &MainMenuWinLayout[screenModeOffset];
        goto common;
    }
    c9 = &InventoryWin;
    c9->Changed = z;
    if (c9->IsMoving != z) {
        currentUIElement = c9;
        targetUIElement = &InventoryWinLayout[screenModeOffset];
        goto common;
    }
    c10 = &TrackWin;
    c10->Changed = z;
    if (c10->IsMoving != z) {
        currentUIElement = c10;
        targetUIElement = &TrackWinLayout[screenModeOffset];
        goto common;
    }
    c11 = &AltAdvWin;
    c11->Changed = z;
    if (c11->IsMoving != z) {
        currentUIElement = c11;
        targetUIElement = &AltAdvWinLayout[screenModeOffset];
        goto common;
    }
    c12 = &FacePickerWin;
    c12->Changed = z;
    if (c12->IsMoving != z) {
        currentUIElement = c12;
        targetUIElement = &FacePickerWinLayout[screenModeOffset];
        goto common;
    }
    return;

common:
    if (currentUIElement != 0) {
        currentUIElement->Changed = 0;
        InitializeOverlayProperties_t* ef = currentUIElement;
        InitializeOverlayProperties_t** ss = &ef;
        if (currentUIElement->IsResizing != 0) {
            if (mouseX >= g_mouse_screen_res_x - 5) {
                mouseX = g_mouse_screen_res_x - 5;
            }
            if (mouseY >= g_mouse_screen_res_y - 5) {
                mouseY = g_mouse_screen_res_y - 5;
            }
            currentUIElement->Changed = 0;
            if (mouseX < currentUIElement->X + 0x2c) {
                currentUIElement->Changed = 0;
                int elemX1 = currentUIElement->X + 0x2c; mouseX = elemX1;
            }
            int y0 = currentUIElement->Y + 0x2c;
            (*ss)->Changed = 0;
            if (mouseY < y0) {
                currentUIElement->Changed = 0;
                int elemY1 = currentUIElement->Y + 0x2c; mouseY = elemY1;
            }


            (*ss)->Changed = 1;
            (*ss)->Width = (mouseX - (*ss)->X) + 4;
            (*ss)->Height = (mouseY - (*ss)->Y) + 4;
            int top = (*ss)->Y;
            (*ss)->Changed = 0;
            int elementX = (*ss)->X;
            targetUIElement->Changed = 1;
            targetUIElement->Width = (mouseX - elementX) + 4;
            targetUIElement->Height = (mouseY - top) + 4;
            Deactivate();
        } else {
            currentUIElement->Changed = 0;
            if (mouseX >= g_mouse_screen_res_x - currentUIElement->Width) {
                currentUIElement->Changed = 0;
                int elemW1 = currentUIElement->Width;
                mouseX = g_mouse_screen_res_x - elemW1 - 1;
            }
            currentUIElement->Changed = 0;
            if (mouseY >= g_mouse_screen_res_y - currentUIElement->Height) {
                currentUIElement->Changed = 0;
                int elemH1 = currentUIElement->Height;
                mouseY = g_mouse_screen_res_y - elemH1 - 1;
            }
            if (mouseX < 3) {
                mouseX = 3;
                if (mouseY < 4) {
                    mouseY = 4;
                }
            } else {
                if (mouseY < 4) {
                    mouseY = 4;
                }
            }
            currentUIElement->Changed = 1;
            currentUIElement->X = mouseX - 2;
            currentUIElement->Y = mouseY - 3;
            targetUIElement->Changed = 1;
            targetUIElement->X = mouseX - 2;
            targetUIElement->Y = mouseY - 3;
            Deactivate();
        }
        Activate();
    }
    return;
}
