// 0x00550988 MusicManager::~MusicManager (Mac, PPC, MMOBUGS; our earlier name CleanupSoundNodeList): it frees the track list;
// EqSoundManager::~EqSoundManager 0x004d4ba8 calls it
#include "MusicManager.h"
#include "MusicTrack.h"
MusicManager::~MusicManager()   // 0x00550988
{
    MusicTrack* node = Head;
    while (node) {
        MusicTrack* next = node->Next;
        delete node;   // ~MusicTrack 0x0054eee2, then operator delete 0x005c63b3
        node = next;
    }
}
