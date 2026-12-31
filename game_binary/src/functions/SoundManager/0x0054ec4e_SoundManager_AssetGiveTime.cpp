// 0x0054ec4e SoundManager::AssetGiveTime (MMOBUGS, beside GiveTime 0x0054ea88; our earlier name GiveTime): it runs SoundAsset::GiveTime 0x0054f989
// on every asset in AssetList; SoundManager::GiveTime 0x0054ea88 jumps here
#include "SoundManager.h"
#include "SoundAsset.h"
void SoundManager::AssetGiveTime() {   // 0x0054ec4e
    SoundAsset* p = AssetList;
    while (p) {
        p->GiveTime();   // 0x0054f989
        p = p->Next;
    }
}
