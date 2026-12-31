
// 0x005500cb ComparePlaylistItemsByTrackNumber (Mp3Manager's qsort compare: by OrderNumber, the added order)
#include "AudioPlayer.h"
#include "Mp3Manager.h"
int __cdecl ComparePlaylistItemsByTrackNumber(AudioPlayer** item1, AudioPlayer** item2) {   // 0x005500cb
    return (*item1)->OrderNumber - (*item2)->OrderNumber;
}
