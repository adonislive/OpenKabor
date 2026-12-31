// 0x0054ec6a SoundManager::AssetAdd (MMOBUGS; our earlier name AddSoundToPlaylist): each SoundAsset's ctor (0x0054f757) adds itself to AssetList
#include "SoundManager.h"
#include "SoundAsset.h"

void SoundManager::AssetAdd(SoundAsset* node)   // 0x0054ec6a
{
    node->Next = AssetList;
    AssetCount++;
    AssetList = node;
}
