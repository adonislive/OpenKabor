
// 0x004d5fbb EqSoundManager_ReleaseZoneSpecificMidi
// MMOBUGS's list names it (EQClasses.cpp:4603); Mac and PPC have none. Ours was SetCurrentZone4. It frees the zone's midi
// (ZoneMidiAsset). Caller: SetCurrentZone 0x004d5512, at each zone change.
// thiscall, no stack params, plain RET

#include "EqSoundManager.h"
#include "SoundObject.h"
#include "MusicManager.h"
#include "SoundAsset.h"
void EqSoundManager::ReleaseZoneSpecificMidi()   // 0x004d5fbb
{
    if (Disabled)
        return;
    if (!ZoneMidiAsset)
        return;
    MusicMgr->Clear(ZoneMidiAsset); // 0x00550a3f
    ZoneMidiAsset->AdjustVolume(0.0f, 0); // 0x0054f9fc
    ZoneMidiAsset->Release(); // 0x0054efb2
    ZoneMidiAsset = 0;
}
