#include "EqSoundManager.h"
#include "CXWnd.h"
#include "CMusicPlayerWnd.h"
#include "Mp3Manager.h"
#include "CComboWnd.h"
// 0x00428ed2 CMusicPlayerWnd_UpdateMusicPlayerComboBox
// Our name. MMOBUGS's list has a protected Update() (EQClasses.h:2911), the one entry left for it; ours says what it
// does (it refills SongSelector from the playlist), so ours stays.

#include "CXStr.h"



void CMusicPlayerWnd::UpdateMusicPlayerComboBox()   // 0x00428ed2
{
    Mp3Manager* snd = g_pEqSoundManager->Mp3Mgr;
    if (snd != 0) {
        int count = snd->GetMusicPlaylistCount(); // 0x00550309
        if (SongSelector != 0) {
            SongSelector->DeleteAll(); // 0x005a18e0
            if (count > 0) {
                int i = 0;
                do {
                    char* str = snd->GetMusicPlaylistItemName(i); // 0x005502ef
                    SongSelector->InsertChoice(str);  // implicit ctor ; 0x005a1750
                    i++;
                } while (i < count);
            }
            int idx = snd->GetCurrentSoundIndex(); // 0x0055033c
            SongSelector->SetChoice(idx); // 0x005a1860
            SongSelector->SetTooltip(SongSelector->GetCurChoiceText()); // 0x005a18b0; SetTooltip 0x00408365
            CurrentSongIndex = idx;
        }
    }
}
