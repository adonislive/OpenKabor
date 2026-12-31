// 0x00550ba6 MusicManager::Enable (MMOBUGS): the MusicManager's on switch; Mp3Manager::Play 0x005501b8 turns it off while
// its stream plays
#include "MusicManager.h"
void MusicManager::Enable(bool enabled)   // 0x00550ba6
{
    Enabled = enabled;
    GiveTime();   // 0x005509ae
}
