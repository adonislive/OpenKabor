
// 0x005500de ComparePlaylistItemsByRandomValue (Mp3Manager's qsort compare: by RandomKey, the shuffle)
#include "AudioPlayer.h"
#include "Mp3Manager.h"
int __cdecl ComparePlaylistItemsByRandomValue(AudioPlayer** item1, AudioPlayer** item2) {   // 0x005500de
    return (*item1)->RandomKey - (*item2)->RandomKey;
}
