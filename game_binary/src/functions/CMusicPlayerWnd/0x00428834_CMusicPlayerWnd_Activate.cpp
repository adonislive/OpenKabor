#include "EqSoundManager.h"
#include "CMusicPlayerWnd.h"
#include "CSliderWnd.h"
#include "Mp3Manager.h"
// 0x00428834 CMusicPlayerWnd_Activate
// MMOBUGS's list's name only (EQClasses.h:2898, void Activate(void), public); Mac and PPC have no CMusicPlayerWnd.
// Ours: Activate__operator__ (its label already said Activate). After the empty call 0x0043777e, if the MP3 manager
// exists it sets the Volume slider from the player's volume, refills the song list (UpdateMusicPlayerComboBox
// 0x00428ed2), shows the window and sets Activated. Not a base virtual.
// Callers: CDisplay::ActivateMainUI 0x004a741b, do_mp3 0x004fa1cc, ExecuteCmd 0x0054050c.

#include "CXWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}


// 0x00428834 CMusicPlayerWnd_Activate
void CMusicPlayerWnd::Activate()   // 0x00428834
{
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    Mp3Manager* sndMgr = g_pEqSoundManager->Mp3Mgr;
    if (sndMgr != 0) {
        if ((void*)Volume != 0) {
            int vol = (int)(sndMgr->GetVolumeLevel() * 20.0); // 0x00550353; 0x005e5fb8
            Volume->SetValue(vol); // 0x005a6c70
        }
        UpdateMusicPlayerComboBox(); // 0x00428ed2
        ((CXWnd*)(this))->Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
