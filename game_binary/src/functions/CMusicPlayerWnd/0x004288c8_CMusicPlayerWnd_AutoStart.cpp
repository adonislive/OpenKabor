#include "EqSoundManager.h"
#include "CMusicPlayerWnd.h"
#include <string.h>  // strcmp (the real C runtime header)
#include "Mp3Manager.h"

// 0x004288c8 CMusicPlayerWnd_AutoStart
// MMOBUGS's list's name only (EQClasses.h:2899, void AutoStart(void), public); Mac and PPC have no CMusicPlayerWnd.
// Ours: CheckAndResetMusicPlayer. It loads the ini (LoadIniInfo 0x00429132), and if a last playlist was saved (LastM3U
// is not "***") it loads that playlist, turns shuffle on if Random was saved and plays if Playing was saved.
// Caller: CDisplay::InitGameUI 0x004a60b5, right after it creates the window.




void CMusicPlayerWnd::AutoStart()   // 0x004288c8
{
    LoadIniInfo();
    if (strcmp(LastM3U, "***") != 0) {  // 0x005c6940; 0x005fd680
        g_pEqSoundManager->Mp3Mgr->ClearMusicPlaylist(); // 0x0055035c
        g_pEqSoundManager->Mp3Mgr->loadMusicPlaylist((char*)((int*)LastM3U)); // 0x005504da
        if (Random != 0) {
            g_pEqSoundManager->Mp3Mgr->SetPlaylistShuffleMode((enum Mp3Manager::SortOrder)1); // 0x005500f5
        }
        if (Playing != 0) {
            g_pEqSoundManager->Mp3Mgr->Play(); // 0x005501b8
        }
    }
}
