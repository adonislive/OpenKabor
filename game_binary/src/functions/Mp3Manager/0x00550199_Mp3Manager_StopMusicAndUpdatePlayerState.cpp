#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

#include "MusicManager.h"
// 0x00550199 Mp3Manager::StopMusicAndUpdatePlayerState (ours; MMOBUGS Stop, a note)
#include "SoundManager.h"
#include "Mp3Manager.h"
// 0x00550199
void Mp3Manager::StopMusicAndUpdatePlayerState()   // 0x00550199 (MMOBUGS Stop: stops the song and gives the game music back)
{
    if (MusicMgr) {
        MusicMgr->Enable(1);   // 0x00550ba6
    }
    SoundMgr->StreamingStop();   // 0x0054edb1
    Playing = 0;
}
