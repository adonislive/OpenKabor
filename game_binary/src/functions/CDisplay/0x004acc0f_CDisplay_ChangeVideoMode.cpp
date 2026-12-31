#include "CEverQuest.h"
extern int g_0x00602608; // Login/CharSelect/InGame state
extern int g_0x006028c8; // FullscreenValue_ReadOnly
extern int g_0x006256e8; // uiWindowWidth
extern int g_0x007986ac; // g_screenResolutionMode
extern int g_0x007986b0; // g_maxHotbarButtons
extern int g_0x00798af0; // g_targetWindowStyle
extern int g_0x007cf264; // g_videoMode
// 0x004acc0f CDisplay_ChangeVideoMode [real_cpp reconstruction]
// char CDisplay::ChangeVideoMode(bool skipUIUpdate)  RET 4, member fn, ECX=this

#include "CDisplay.h"
extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "EQ_Main.h"
#include "CXWndManager.h"
#define VMFLAG(bit) ((g_0x00602608 == 0x10) ? (bit) : ((bit) << 16))
#define VP5() g_viewport_left = 0x164; g_viewport_top = 0x1b; g_viewport_right = 0x264; g_viewport_bottom = 0x19b   // 0x0079854e

#include "EQ_TextIO.h"
typedef void (__cdecl *DispFn)(int);

#include "EQGfx_Dx8.h"   // t3dUpdateDisplay, t3dDeviceSupportsResolution, t3dSetCameraLens, t3dClearRenderToBlack




#include "EQ_3DView.h"
#include "EQMisc.h"   // g_ScreenMode
// 0x004acc0f
char CDisplay::ChangeVideoMode(int skipUIUpdate)
{
    register int z = 0;
    int forceUIUpdate = skipUIUpdate;
    int res;
    char cz = 0;
    CDisplay* self = this;
    int sm;
    int vm;
    int vmEnum;
    float ew, eh, easpect;

    if (g_bNewUI != cz) {
        // ---- new-UI fast path ----
        if (g_ScreenMode != g_0x006028c8) {
            DispFn upd = t3dClearRenderToBlack;   // 0x007f98ac
            upd(0);
            t3dUpdateDisplay(self->RenderContext);   // 0x007f9bc8
            upd(0);
        }
        float fw = (float)((int)g_viewport_right - (int)g_viewport_left);
        float fh = (float)((int)(short)g_viewport_bottom - (int)(short)g_viewport_top);   // 0x0079854e
        float faspect = fw / fh;
        self->LastResult = t3dSetCameraLens(   // 0x007f9ae0
            self->Camera,
            self->FieldOfView,
            faspect,
            self->HitherClip,
            self->YonClip);
        ResetRenderWindow(); // 0x0049f5d8
        res = g_ScreenMode;
        g_0x006028c8 = res;
        self->LastResult = z;
        goto L_exit;
    }

    g_0x007986ac = -1;
    g_0x007986b0 = 0xb;
    g_0x006256e8 = 0x140;

    sm = g_ScreenMode;
    vm = g_VideoMode;   // 0x007cf264
    switch (sm) {
    case 1: {
        // case 1 (0x004ad7ef)
        if (g_0x00798af0 != z) {
        if (vm == 4) {
            res = t3dDeviceSupportsResolution(VMFLAG(0x10));   // 0x007f9974
            if (res == z) goto L_ada3a;
            self->NotifyVideoModeChange(VMFLAG(0x10));   // 0x004acbe9
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x640;
            g_mouse_screen_res_y = 0x4b0;
            g_viewport_left = 0x77;
            g_viewport_right = 0x207;
            g_viewport_bottom = 0x140;   // 0x0079854e
            g_0x007986ac = 4;
        } else if (vm == 3) {
            res = t3dDeviceSupportsResolution(VMFLAG(8));   // 0x007f9974
            if (res == z) goto L_ada3a;
            self->NotifyVideoModeChange(VMFLAG(8));   // 0x004acbe9
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x500;
            g_mouse_screen_res_y = 0x400;
            g_viewport_left = 0x77;
            g_viewport_right = 0x207;
            g_viewport_bottom = 0x140;   // 0x0079854e
            g_0x007986ac = 3;
        } else if (vm == 2) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_ada3a;
            self->NotifyVideoModeChange(VMFLAG(4));   // 0x004acbe9
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x400;
            g_mouse_screen_res_y = 0x300;
            g_viewport_left = 0x77;
            g_viewport_right = 0x207;
            g_viewport_bottom = 0x140;   // 0x0079854e
            g_0x007986ac = 2;
        } else if (vm == 1) {
            res = t3dDeviceSupportsResolution(VMFLAG(2));   // 0x007f9974
            if (res == z) goto L_ada3a;
            self->NotifyVideoModeChange(VMFLAG(2));   // 0x004acbe9
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x320;
            g_mouse_screen_res_y = 0x258;
            g_viewport_left = 0x77;
            g_viewport_right = 0x207;
            g_viewport_bottom = 0x140;   // 0x0079854e
            g_0x007986ac = 1;
        } else {
L_ada3a:
            self->NotifyVideoModeChange(VMFLAG(1));   // 0x004acbe9
            g_viewport_top = z;   // 0x0079854a
            g_0x007986ac = z;
            g_mouse_screen_res_x = 0x280;
            g_mouse_screen_res_y = 0x1e0;
            g_viewport_left = 0x77;
            g_viewport_right = 0x207;
            g_viewport_bottom = 0x140;   // 0x0079854e
        }
        {
            int fs = g_0x006028c8;
            if (fs == 2 || fs == 3) {
                DispFn upd9 = t3dClearRenderToBlack;   // 0x007f98ac
                upd9(0);
                t3dUpdateDisplay(self->RenderContext);   // 0x007f9bc8
                upd9(0);
                if ((int)g_pEQMain != z)
                    g_pEQMain->NeedsRedraw = 1;
            }
            if (g_0x006028c8 != 7 && (int)g_pEQMain != z)
                g_pEQMain->NeedsRedraw = 1;
        }
        goto L_adb46;
        }
        // 0x004adaee -- textually last, falls into L_adb46
        self->NotifyVideoModeChange(VMFLAG(1));   // 0x004acbe9
        g_mouse_screen_res_x = 0x280;
        g_mouse_screen_res_y = 0x1e0;
        g_viewport_left = 0x77;
        g_viewport_top = z;   // 0x0079854a
        g_viewport_right = 0x207;
        g_viewport_bottom = 0x140;   // 0x0079854e
        g_0x007986ac = z;
        goto L_adb46;
    }
    case 2: {
        // case 2 (0x004ad48e)
        InitializeOverlayProperties_t* em;
        if (vm == 4) {
            res = t3dDeviceSupportsResolution(VMFLAG(0x10));   // 0x007f9974
            if (res == z) goto L_ad735;
            if (g_bNewUI == z) {
                em = &g_pEQMain->ChatWinLayout[5];
                em->Changed = 0;
                g_0x006256e8 = em->Width - 0x28;
            }
            self->NotifyVideoModeChange(VMFLAG(0x10));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x640;
            g_mouse_screen_res_y = 0x4b0;
            g_viewport_right = 0x640;
            g_viewport_bottom = 0x4b0;   // 0x0079854e
            goto L_ad758;
        } else if (vm == 3) {
            res = t3dDeviceSupportsResolution(VMFLAG(8));   // 0x007f9974
            if (res == z) goto L_ad735;
            if (g_bNewUI == z) {
                em = &g_pEQMain->ChatWinLayout[4];
                em->Changed = 0;
                g_0x006256e8 = em->Width - 0x28;
            }
            self->NotifyVideoModeChange(VMFLAG(8));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x500;
            g_mouse_screen_res_y = 0x400;
            g_viewport_right = 0x500;
            g_viewport_bottom = 0x400;   // 0x0079854e
            goto L_ad758;
        } else if (vm == 2) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_ad735;
            if (g_bNewUI == z) {
                em = &g_pEQMain->ChatWinLayout[3];
                em->Changed = 0;
                g_0x006256e8 = em->Width - 0x28;
            }
            self->NotifyVideoModeChange(VMFLAG(4));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x400;
            g_mouse_screen_res_y = 0x300;
            g_viewport_right = 0x400;
            g_viewport_bottom = 0x300;   // 0x0079854e
            goto L_ad758;
        } else if (vm == 1) {
            res = t3dDeviceSupportsResolution(VMFLAG(2));   // 0x007f9974
            if (res != z) {
                if (g_bNewUI == z) {
                    em = &g_pEQMain->ChatWinLayout[2];
                    em->Changed = 0;
                    g_0x006256e8 = em->Width - 0x28;
                }
                self->NotifyVideoModeChange(VMFLAG(2));   // 0x004acbe9
                g_viewport_left = z;
                g_viewport_top = z;   // 0x0079854a
                g_mouse_screen_res_x = 0x320;
                g_mouse_screen_res_y = 0x258;
                g_viewport_right = 0x320;
                g_viewport_bottom = 0x258;   // 0x0079854e
                goto L_ad758;
            }
        } else goto L_ad73e;

L_ad735:
        if (g_bNewUI == z) {
L_ad73e:
            em = &g_pEQMain->ChatWinLayout[1];
                em->Changed = 0;
                g_0x006256e8 = em->Width - 0x28;
        }
        self->NotifyVideoModeChange(VMFLAG(1));   // 0x004acbe9
        g_viewport_left = z;
        g_viewport_top = z;   // 0x0079854a
        g_mouse_screen_res_x = 0x280;
        g_mouse_screen_res_y = 0x1e0;
        g_viewport_right = 0x280;
        g_viewport_bottom = 0x1e0;   // 0x0079854e
L_ad758:
        if (g_pEQMain != 0 && forceUIUpdate == z) {
            forceUIUpdate = 1;
            g_pEQMain->Deactivate();   // vtable[2]
            g_pEQMain->CurrentScreen = 0;
            g_pEQMain->Activate();   // vtable[1]
        }
        goto L_adb46;
    }
    case 3: {
        // case 3 (0x004ad230)
        if (vm == 4) {
            res = t3dDeviceSupportsResolution(VMFLAG(0x10));   // 0x007f9974
            if (res == z) goto L_ad436;
            self->NotifyVideoModeChange(VMFLAG(0x10));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x640;
            g_mouse_screen_res_y = 0x4b0;
            g_viewport_right = 0x640;
            g_viewport_bottom = 0x4b0;   // 0x0079854e
        } else if (vm == 3) {
            res = t3dDeviceSupportsResolution(VMFLAG(8));   // 0x007f9974
            if (res == z) goto L_ad436;
            self->NotifyVideoModeChange(VMFLAG(8));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x500;
            g_mouse_screen_res_y = 0x400;
            g_viewport_right = 0x500;
            g_viewport_bottom = 0x400;   // 0x0079854e
        } else if (vm == 2) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_ad436;
            self->NotifyVideoModeChange(VMFLAG(4));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x400;
            g_mouse_screen_res_y = 0x300;
            g_viewport_right = 0x400;
            g_viewport_bottom = 0x300;   // 0x0079854e
        } else if (vm == 1) {
            res = t3dDeviceSupportsResolution(VMFLAG(2));   // 0x007f9974
            if (res == z) goto L_ad436;
            self->NotifyVideoModeChange(VMFLAG(2));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x320;
            g_mouse_screen_res_y = 0x258;
            g_viewport_right = 0x320;
            g_viewport_bottom = 0x258;   // 0x0079854e
        } else {
L_ad436:
            self->NotifyVideoModeChange(VMFLAG(1));   // 0x004acbe9
            g_viewport_left = z;
            g_viewport_top = z;   // 0x0079854a
            g_mouse_screen_res_x = 0x280;
            g_mouse_screen_res_y = 0x1e0;
            g_viewport_right = 0x280;
            g_viewport_bottom = 0x1e0;   // 0x0079854e
        }
        goto L_adb46;
    }
    case 4: {
        // case 4 (0x004ad20b)
        g_viewport_left = 0x48;
        g_viewport_top = z;   // 0x0079854a
        g_viewport_right = 0x15a;
        g_viewport_bottom = 0x140;   // 0x0079854e
        goto L_adb7e;
    }
    case 5: {
        // case 5 (0x004acf91)
        if (g_0x00798af0 != z) {
        if (vm == 4) {
            res = t3dDeviceSupportsResolution(VMFLAG(0x10));   // 0x007f9974
            if (res == z) goto L_ad189;
            self->NotifyVideoModeChange(VMFLAG(0x10));   // 0x004acbe9
            VP5();
            g_0x007986ac = 4;
            goto L_ad1e0;
        } else if (vm == 3) {
            res = t3dDeviceSupportsResolution(VMFLAG(8));   // 0x007f9974
            if (res == z) goto L_ad189;
            self->NotifyVideoModeChange(VMFLAG(8));   // 0x004acbe9
            VP5();
            g_0x007986ac = 3;
            goto L_ad1e0;
        } else if (vm == 2) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_ad189;
            self->NotifyVideoModeChange(VMFLAG(4));   // 0x004acbe9
            VP5();
            g_0x007986ac = 2;
            goto L_ad1e0;
        } else if (vm == 1) {
            res = t3dDeviceSupportsResolution(VMFLAG(2));   // 0x007f9974
            if (res != z) {
                self->NotifyVideoModeChange(VMFLAG(2));   // 0x004acbe9
                VP5();
                g_0x007986ac = 1;
                goto L_ad1e0;
            }
        }
L_ad189:
        g_0x007986ac = z;
        VP5();
        goto L_ad1e0;
        }
        VP5();
        g_0x007986ac = z;
L_ad1e0:
        if (g_0x006028c8 == 2) {
            DispFn upd5 = t3dClearRenderToBlack;   // 0x007f98ac
            upd5(0);
            t3dUpdateDisplay(self->RenderContext);   // 0x007f9bc8
            upd5(0);
        }
        goto L_adb46;
    }
    case 6: {
        // case 6 (0x004ace66)
        if (g_0x00798af0 == z) goto L_acf68;
        vmEnum = 4;
        if (vm == vmEnum) {
            res = t3dDeviceSupportsResolution(VMFLAG(0x10));   // 0x007f9974
            if (res == z) goto L_acf68;
            g_viewport_left = 0x75;
            g_viewport_top = 0x14;   // 0x0079854a
            g_viewport_right = 0x175;
            g_viewport_bottom = 0x194;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
        vmEnum = 3;
        if (vm == vmEnum) {
            res = t3dDeviceSupportsResolution(VMFLAG(8));   // 0x007f9974
            if (res == z) goto L_acf68;
            g_viewport_left = 0x75;
            g_viewport_top = 0x14;   // 0x0079854a
            g_viewport_right = 0x175;
            g_viewport_bottom = 0x194;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
        vmEnum = 2;
        if (vm == vmEnum) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_acf68;
            g_viewport_left = 0x75;
            g_viewport_top = 0x14;   // 0x0079854a
            g_viewport_right = 0x175;
            g_viewport_bottom = 0x194;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
        vmEnum = 1;
        if (vm == vmEnum) {
            res = t3dDeviceSupportsResolution(VMFLAG(2));   // 0x007f9974
            if (res == z) goto L_acf68;
            g_viewport_left = 0x75;
            g_viewport_top = 0x14;   // 0x0079854a
            g_viewport_right = 0x175;
            g_viewport_bottom = 0x194;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
L_acf68:
        g_viewport_left = 0x75;
        g_viewport_top = 0x14;   // 0x0079854a
        g_viewport_right = 0x175;
        g_viewport_bottom = 0x194;   // 0x0079854e
        g_0x007986ac = z;
        goto L_adb46;
    }
    case 7: {
        // case 7 (0x004acd4b)
        if (g_0x00798af0 == z) goto L_ace3d;
        vmEnum = 4;
        if (vm == vmEnum) {
            res = VMFLAG(0x10);
            goto L_ace08;
        }
        vmEnum = 3;
        if (vm == vmEnum) {
            res = VMFLAG(8);
            goto L_ace08;
        }
        vmEnum = 2;
        if (vm == vmEnum) {
            res = t3dDeviceSupportsResolution(VMFLAG(4));   // 0x007f9974
            if (res == z) goto L_ace3d;
            g_viewport_left = 0x214;
            g_viewport_top = 0x20;   // 0x0079854a
            g_viewport_right = 0x274;
            g_viewport_bottom = 0xe0;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
        vmEnum = 1;
        if (vm == vmEnum) {
            res = VMFLAG(2);
            goto L_ace08;
        }
        goto L_ace3d;
L_ace08:
        res = t3dDeviceSupportsResolution(res);   // 0x007f9974
        if (res != z) {
            g_viewport_left = 0x214;
            g_viewport_top = 0x20;   // 0x0079854a
            g_viewport_right = 0x274;
            g_viewport_bottom = 0xe0;   // 0x0079854e
            g_0x007986ac = vmEnum;
            goto L_adb46;
        }
L_ace3d:
        g_viewport_left = 0x214;
        g_viewport_top = 0x20;   // 0x0079854a
        g_viewport_right = 0x274;
        g_viewport_bottom = 0xe0;   // 0x0079854e
        g_0x007986ac = z;
        goto L_adb46;
    }
    default: {
        // default (0x004acd20)
        g_viewport_left = 0x77;
        g_viewport_top = z;   // 0x0079854a
        g_viewport_right = 0x207;
        g_viewport_bottom = 0x140;   // 0x0079854e
        g_0x007986ac = z;
        goto L_adb7e;
    }
    }

L_adb46:
    if (g_bNewUI != z) {
        if ((int)g_pCXWndManager != z) {   // 0x00809db4
            g_pCXWndManager->ScreenWidth = g_mouse_screen_res_x;   // 0x00809db4
            g_pCXWndManager->ScreenHeight = g_mouse_screen_res_y;   // 0x00809db4
        }
        goto L_adbc1;
    }
L_adb7e:
    vmEnum = 2;
    if ((int)g_pEQMain != z && forceUIUpdate == z) {
        g_pEQMain->Deactivate();   // vtable[2]
        if (g_ScreenMode == vmEnum)
            g_pEQMain->MenuPage = 0;
        g_pEQMain->Activate();   // vtable[1]
    }
    if (g_p3DView != (EQ_3DView*)z)
        g_p3DView->UpdateRects(); // 0x0043bec9
L_adbc1:
    ew = (float)((int)g_viewport_right - (int)g_viewport_left);
    eh = (float)((int)(short)g_viewport_bottom - (int)(short)g_viewport_top);   // 0x0079854e
    easpect = ew / eh;
    res = t3dSetCameraLens(   // 0x007f9ae0
        self->Camera,
        self->FieldOfView,
        easpect,
        self->HitherClip,
        self->YonClip);
    self->LastResult = res;
    if (res == z) {
        ResetRenderWindow(); // 0x0049f5d8
        if (g_ScreenMode != g_0x006028c8 && g_ScreenMode != 7 && g_0x006028c8 != 7 &&
            g_pEverQuest->GameState == 5 && g_pTextIO != 0 && g_bNewUI == z) {
            g_pTextIO->UpdateBufferFromRawTextLines(); // 0x0049bca4
        }
        self->LastResult = z;
        g_0x006028c8 = g_ScreenMode;
        res = g_ScreenMode;
    }
L_exit:
    return (char)res;
}
