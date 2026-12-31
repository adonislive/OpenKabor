// 0x0054ec89 SoundManager::AssetRemove (MMOBUGS; our earlier name RemoveSoundObjectFromList): each SoundAsset's dtor (0x0054f8c0) takes itself off AssetList
#include "SoundManager.h"
#include "SoundAsset.h"

void SoundManager::AssetRemove(SoundAsset* target)   // 0x0054ec89
{
    SoundAsset** prev = &AssetList;

    for (SoundAsset* current = AssetList; current; ) {
        SoundAsset* next = current->Next;
        if (current == target) {
            current->Next = 0;
            *prev = next;
            AssetCount--;
            return;
        }
        prev = &current->Next;
        current = next;
    }
}
