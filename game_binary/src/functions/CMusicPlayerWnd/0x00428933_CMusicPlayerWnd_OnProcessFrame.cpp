#include "EqSoundManager.h"
#include "CDisplay.h"
#include "CMusicPlayerWnd.h"
#include "Mp3Manager.h"

// 0x00428933 CMusicPlayerWnd_OnProcessFrame



int CMusicPlayerWnd::OnProcessFrame()   // 0x00428933
{
    if (Activated != 0) {
        int timer = g_pDisplay->GameTimeMs;
        if ((int)(timer - LastTimerValue) > 250) {
            LastTimerValue = timer;
            Mp3Manager* sndMgr = g_pEqSoundManager->Mp3Mgr;
            if (sndMgr != 0) {
                int idx = sndMgr->GetCurrentSoundIndex(); // 0x0055033c
                if (idx != CurrentSongIndex) {
                    UpdateMusicPlayerComboBox(); // 0x00428ed2
                }
            }
            UpdateButtons(); // 0x00428f69
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_OnProcess_stub::g_0x00573490())
}
