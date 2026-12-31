#include "CGemsGameWnd.h"
#include "CSidlScreenWnd.h"
#include "CLabel.h"
// 0x0041d83b CGemsGameWnd_HandleLButtonUp

#pragma optimize("y", off)
#include "CXWnd.h"
int CGemsGameWnd::HandleLButtonUp(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x0041d83b
{
    if (GameView) {
        CXRect rect = GameView->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&mouseFlags) >> 16;
        if (mouseX >= rect.left && mouseX < rect.right &&
            mouseY >= rect.top && mouseY < rect.bottom &&
            flagsHi != 1) {
            TogglePause(); // 0x0041d930
        }
    }
    return 0;
}
#pragma optimize("", on)
