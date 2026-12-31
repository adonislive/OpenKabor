
// 0x004d54c1 EqSoundManager_SetMusicSelection
#include "EqSoundManager.h"
#include "MusicManager.h"
void EqSoundManager::SetMusicSelection(int sel, char play)   // 0x004d54c1
{
    if(Disabled) return;
    if(play) {
        MusicMgr->Play(sel); // 0x00550b63
    } else {
        MusicMgr->Stop(sel); // 0x00550b86
    }
}
