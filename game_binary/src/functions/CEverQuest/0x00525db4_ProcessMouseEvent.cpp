#include "EQ_Bag.h"
#include "EQ_CharSelS.h"
#include "EQ_Requestor.h"
#include "EQ_TextIO.h"
#include "EQ_Book.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798584[];   // container of the data around 0x00798584
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x007f95c4[];   // container of the data around 0x007f95c4
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern int g_0x0079860c; // lastServerMsgID
extern int g_0x00798610; // lastClientMsgID
extern int g_0x00798624; // g_rightClickProcessed
extern int g_0x00798628; // g_leftClickProcessed
extern int g_0x0079862c; // _MouseRightClickTimer
extern int g_0x00798630; // _MouseLeftClickTimer
extern int g_0x007989dc; // trackingFlags
extern int g_0x008092e8; // MouseX
extern int g_0x008092ec; // MouseY
#include "CXWndManager.h"
// 0x00525db4 ProcessMouseEvent  __cdecl void
extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" short g_0x008092f0; // XMove
extern "C" short g_0x008092f4; // YMove
extern "C" short g_0x008092f8; // ZMove
extern "C" short g_0x00798580; // mouse_client_x
extern "C" int  g_0x007989d4;  // _currentTime
extern "C" char g_0x00798570;  // flag
#include "EQ_Main.h"

#include "EQMisc.h"   // EqGetTime 0x004f35e0
unsigned int __cdecl GetMouseInputData();  // 0x0055b3b9


#include "StringTable.h"
#include "EQ_Character.h"

#include "CEverQuest.h"

void __cdecl ProcessMouseEvent()   // 0x00525db4
{
    int zero = 0;
    int currentTime;
    int r;

    int mode = g_pEverQuest->GameState;
    if (mode != 2 && mode != 1 && mode != 5) return;
    if (g_pSelf != (EQPlayer*)zero && mode == 5 && (char)g_pSelf->StandingState == 0x66) return;

    if (g_SafelockPassword[0] != (char)zero) {
        if (is_left_mouse_down_from_dinput != (char)zero || is_right_mouse_down_from_dinput != (char)zero) {   // 0x00798616, 0x00798617
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_TO, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        }
        return;
    }

    currentTime = EqGetTime();
    if (g_bNewUI != (char)zero) {
        if (g_pCharInfo->Cur_HP(0) < 1) return; // 0x004b912f
        char stunned = (char)g_pCharInfo->StunnedState;
        if (stunned == 3) return;
        if (stunned != 4) goto LAB_e94;
        return;
    } else {
        if (g_pCharSelS == (EQ_CharSelS*)zero) {
            if (g_pCharInfo->Cur_HP(0) < 1) return; // 0x004b912f
        }
    }
LAB_e94:
    GetMouseInputData();   // 0x0055b3b9
    {
        int mx = mouse_client_x_dinput_accum;   // 0x008092e8
        int my = mouse_client_y_dinput_accum;   // 0x008092ec
        g_MouseWheelDelta = g_0x008092f8;   // 0x00798584
        g_MouseDeltaX = g_0x008092f0;   // 0x00798586
        mouse_client_x = (short)mx;   // 0x00798580
        mouse_client_y = (short)my;   // 0x00798582
        g_MouseDeltaY = g_0x008092f4;   // 0x00798588
        if (g_0x0079860c != mx || g_0x00798610 != my) {
            g_0x007989dc = zero;
            g_0x007989d4 = EqGetTime();
        }
    }

    g_pEverQuest->HandleMouseWheelZoom(g_MouseWheelDelta); // 0x00798584; 0x00546f3f

    if (is_left_mouse_down_from_dinput != (char)zero) {   // 0x00798617
        if (is_left_mouse_down == (char)zero) {   // 0x00798614
            g_0x00798630 = currentTime;
            if ((int)g_pCXWndManager != zero && is_right_mouse_look_down == (char)zero) {   // 0x00809db4; 0x007985ea
                int hx = mouse_client_x_dinput_accum;   // 0x008092e8
                if (g_pCXWndManager->HandleLButtonDown(CXPoint(hx, mouse_client_y_dinput_accum)) != 0) // 0x008092ec; 0x00809db4; 0x0059f270
                    goto LAB_1d5;
            }
            g_pEverQuest->LMouseDown((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x005465aa
            goto LAB_1d5;
        } else {
            if ((unsigned int)(currentTime - g_0x00798630) > 0x2ee) {
                if (g_LeftMouseHoldHandled == (char)zero) {   // 0x007f95c4
                    g_LeftMouseHoldHandled = 1;   // 0x007f95c4
                    if (is_right_mouse_look_down == (char)zero && (int)g_pCXWndManager != zero) {   // 0x00809db4; 0x007985ea
                        int lx = mouse_client_x_dinput_accum;   // 0x008092e8
                        if (g_pCXWndManager->HandleLButtonHeld(CXPoint(lx, mouse_client_y_dinput_accum)) != 0) // 0x008092ec; 0x00809db4; 0x0059fd80
                            goto LAB_1d5;
                    }
                }
            }
            goto LAB_1d5;
        }
    } else {
        if (is_left_mouse_down != (char)zero) {   // 0x00798614
            g_MouseForward = (char)zero;   // 0x00798570
            if ((int)g_pCXWndManager != zero) {   // 0x00809db4
                if (is_right_mouse_look_down != (char)zero) {   // 0x007985ea
                    if (g_0x00798628 == zero && g_LeftMouseHoldHandled != 1)   // 0x007f95c4
                        g_pEverQuest->LMouseUp((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x00531614
                } else {
                    int mouseX = mouse_client_x_dinput_accum;   // 0x008092e8
                    if (g_LeftMouseHoldHandled != 1) {   // 0x007f95c4
                        r = g_pCXWndManager->HandleLButtonUp(CXPoint(mouseX, mouse_client_y_dinput_accum));   // 0x008092ec; 0x00809db4; 0x005a0160
                        if (r == zero && g_0x00798628 == zero)
                            g_pEverQuest->LMouseUp((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x00531614
                    } else {
                        r = g_pCXWndManager->HandleLButtonUpAfterHeld(CXPoint(mouseX, mouse_client_y_dinput_accum)); // 0x008092ec; 0x00809db4; 0x0059fe70
                        if (r == zero && g_0x00798628 == zero)
                            g_pEverQuest->LMouseUp((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x00531614
                    }
                }
            } else {
                if (g_0x00798628 == zero) {
                    g_pEverQuest->LMouseUp((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x00531614
                } else {
                    if (g_pRequestor != (EQ_Requestor*)zero) {
                        g_pRequestor->MouseDown = zero;
                        g_pRequestor->PressedButton = -1;
                    }
                    if (g_pEQMain != (EQ_Main*)zero) {
                        g_pEQMain->MouseIsDown = zero;
                        g_pEQMain->ReleasedAction = g_pEQMain->PressedAction;
                        g_pEQMain->PressedAction = -1;
                        g_pEQMain->LastActionCode = -1;
                        g_pEQMain->List0ScrollDragging = zero;
                        g_pEQMain->GmTeachableScrollDragging = zero;
                        g_pEQMain->GmKnownScrollDragging = zero;
                        g_pEQMain->TrackScrollDragging = zero;
                    }
                    if (g_pBag2 != (EQ_Bag*)zero) {
                        g_pBag2->MouseDown = zero;
                        g_pBag2->PressedButton = -1;
                    }
                    if (g_pBag1 != (EQ_Bag*)zero) {
                        g_pBag1->MouseDown = zero;
                        g_pBag1->PressedButton = -1;
                    }
                    if (g_pBook != (EQ_Book*)zero) {
                        g_pBook->MouseDown = zero;
                        g_pBook->PressedButton = -1;
                    }
                    if (g_pHSlider != (EQ_HSlider*)zero) {
                        g_pHSlider->MouseDown = zero;
                        g_pHSlider->PressedButton = -1;
                        g_pHSlider->Dragging = zero;
                    }
                    if (g_pHSlider2 != (EQ_HSlider2*)zero) {
                        g_pHSlider2->MouseDown = zero;
                        g_pHSlider2->PressedButton = -1;
                        g_pHSlider2->Dragging = zero;
                    }
                    if (g_pTextIO != (EQ_TextIO*)zero) {
                        g_pTextIO->PressedButton = -1;
                        g_pTextIO->ThumbDragging = zero;
                        g_pTextIO->Unknown1E6 = (short)zero;
                        g_pTextIO->Unknown1E4 = -1;
                        g_pTextIO->MouseDown = zero;
                    }
                }
            }
            g_0x00798628 = zero;
            g_0x00798630 = zero;
        }
        g_LeftMouseHoldHandled = (char)zero;   // 0x007f95c4
    }

LAB_1d5:
    is_left_mouse_down = is_left_mouse_down_from_dinput;   // 0x00798614; 0x00798617
    if (is_right_mouse_down_from_dinput != (char)zero) {   // 0x00798616
        if (is_right_mouse_down == (char)zero) {   // 0x00798615
            g_0x0079862c = currentTime;
            if ((int)g_pCXWndManager != zero) {   // 0x00809db4
                int sx = mouse_client_x_dinput_accum;   // 0x008092e8
                if (g_pCXWndManager->HandleRButtonDown(CXPoint(sx, mouse_client_y_dinput_accum)) != 0)   // 0x008092ec; 0x00809db4; 0x005a02f0
                    goto LAB_6304;
            }
            g_pEverQuest->RMouseDown((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x0054699d
            goto LAB_6304;
        } else {
            if (is_right_mouse_look_down == (char)zero) {   // 0x007985ea
                if ((unsigned int)(currentTime - g_0x0079862c) > 0x2ee) {
                    if (g_RightMouseHoldHandled == (char)zero) {   // 0x007f95c5
                        g_RightMouseHoldHandled = 1;   // 0x007f95c5
                        if ((int)g_pCXWndManager != zero) {   // 0x00809db4
                            int rx2 = mouse_client_x_dinput_accum;   // 0x008092e8
                            if (g_pCXWndManager->HandleRButtonHeld(CXPoint(rx2, mouse_client_y_dinput_accum)) != 0) // 0x008092ec; 0x00809db4; 0x0059ff70
                                goto LAB_6304;
                        }
                    }
                }
            }
            goto LAB_6304;
        }
    } else {
        if (is_right_mouse_down == (char)zero) goto LAB_62fe;   // 0x00798615
        if ((int)g_pCXWndManager != zero) {   // 0x00809db4
            if (is_right_mouse_look_down != (char)zero) goto LAB_62d9;   // 0x007985ea
            int rx = mouse_client_x_dinput_accum;   // 0x008092e8
            if (g_RightMouseHoldHandled != 1) {   // 0x007f95c5
                if (g_pCXWndManager->HandleRButtonUp(CXPoint(rx, mouse_client_y_dinput_accum)) != 0) // 0x008092ec; 0x00809db4; 0x005a0440
                    goto LAB_62f2;
                goto LAB_62d1;
            }
            g_pCXWndManager->HandleRButtonUpAfterHeld(CXPoint(rx, mouse_client_y_dinput_accum)); // 0x008092ec; 0x00809db4; 0x005a0060
            goto LAB_62f2;
        }
        goto LAB_62c9;
    }

LAB_62c9:
    if (is_right_mouse_look_down != (char)zero) goto LAB_62d9;   // 0x007985ea
LAB_62d1:
    if (g_0x00798624 != zero) goto LAB_62f2;
LAB_62d9:
    g_pEverQuest->RMouseUp((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x00546b71
LAB_62f2:
    g_0x00798624 = zero;
    g_0x0079862c = zero;
LAB_62fe:
    g_RightMouseHoldHandled = (char)zero;   // 0x007f95c5

LAB_6304:
    is_right_mouse_down = is_right_mouse_down_from_dinput;   // 0x00798616, 0x00798615
    if (g_bNewUI == (char)zero) {
        g_pEverQuest->MouseMove((short)mouse_client_x_dinput_accum, (short)mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x005464b6
    }
}
