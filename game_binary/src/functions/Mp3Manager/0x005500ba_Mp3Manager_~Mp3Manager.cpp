// 0x005500ba Mp3Manager::~Mp3Manager (Mac, PPC, MMOBUGS; our earlier name Cleanup): it stops the song and clears the playlist
#include "Mp3Manager.h"
Mp3Manager::~Mp3Manager()   // 0x005500ba
{
    StopMusicAndUpdatePlayerState(); // 0x00550199
    ClearMusicPlaylist(); // 0x0055035c
}
