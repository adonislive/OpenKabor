// 0x0054ea88 SoundManager::GiveTime (Mac, PPC, MMOBUGS; our earlier name SoundManager_GiveTime, a free stand-in): it jumps to
// AssetGiveTime 0x0054ec4e
#include "SoundManager.h"
void SoundManager::GiveTime() {   // 0x0054ea88
    AssetGiveTime();   // 0x0054ec4e
}
