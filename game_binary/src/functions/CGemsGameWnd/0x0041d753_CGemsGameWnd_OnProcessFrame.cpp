#include "CDisplay.h"
#include "CGemsGameWnd.h"

// 0x0041d753 CGemsGameWnd_OnProcessFrame
struct CGemsGameWnd;


#pragma optimize("s", on)
int CGemsGameWnd::OnProcessFrame()   // 0x0041d753
{
    if (GameActive != 0) {
        UpdateDisplay();   // 0x0041e6f2 (the class's own member)
        int state = GameState;
        if (state == 1) {
            Update(); // 0x0041e4dd
        } else if (state == 3) {
            Update(); // 0x0041e4dd
        } else if (state == 2) {
            int v = DisplayMode;
            GameState = v;
            if (v == -1) {
                GameState = 1;
            } else if (v == 3) {
                NextFrameTime = g_pDisplay->GameTimeMs + 0x7d0;
            }
        } else if (state == 4) {
            if (NewHighScoreIndex != -1) {
                GameState = 2;
                DisplayMode = 5;
                EventTime = g_pDisplay->GameTimeMs + 0x7d0;
            }
        }
        CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CGemsGameWnd_v*)this)->g_0x00573490())
    }
    return 0;
}
#pragma optimize("", on)
