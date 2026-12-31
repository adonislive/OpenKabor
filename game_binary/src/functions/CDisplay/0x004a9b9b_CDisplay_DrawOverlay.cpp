extern int g_0x007986ac; // best guess: g_screenResolutionMode

// 0x004a9b9b CDisplay_DrawOverlay
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_ScreenMode
#include "EQGfx_Dx8.h"   // t3dOverlayApply
extern "C" unsigned char g_0x008092d8;
struct tagPOINT { int x; int y; };
struct tagRECT { int left; int top; int right; int bottom; };
// 0x004a9b9b
void CDisplay::DrawOverlay(int overlayId, tagRECT* sourceRect, tagPOINT* destPosition, int unused)
{
    int destX = destPosition->x;
    int destY = destPosition->y;

    EQPlayer* controlled = g_pControlledPlayer;
    if (controlled != 0) {
        EQPMInfo* actor = controlled->ActorInfo;
        if (actor != 0) {
            if ((char)actor->IsBlind != 0) {
                return;
            }
        }
    }

    if (g_bNewUI != 0) {
        if (sourceRect->left == 0 && sourceRect->right == 0x280
            && sourceRect->top == 0 && sourceRect->bottom == 0x1e0) {
            destX = destX + (g_mouse_screen_res_x - 0x280) / 2;
            destY = destY + (g_mouse_screen_res_y - 0x1e0) / 2;
        }
    } else {
        int screenMode = g_ScreenMode;
        if (screenMode == 1 || screenMode == 5 || screenMode == 6) {
            int resMode = g_0x007986ac;
            if (resMode == 1) {
                destX += 0x50;
                destY += 0x3c;
            }
            if (resMode == 2) {
                destX += 0xc0;
                destY += 0x90;
            }
            if (resMode == 3) {
                destX += 0x140;
                destY += 0x110;
            }
            if (resMode == 4) {
                destX += 0x1e0;
                destY += 0x168;
            }
        }
    }

    t3dOverlayApply(overlayId, destX, destY, (int*)sourceRect);   // 0x007f9a7c
}
