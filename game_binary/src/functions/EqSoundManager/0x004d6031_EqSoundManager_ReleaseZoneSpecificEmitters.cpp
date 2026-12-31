// 0x004d6031 EqSoundManager_ReleaseZoneSpecificEmitters
// MMOBUGS's list names it (EQClasses.cpp:4609); Mac and PPC have none. Ours was SetCurrentZone3. It removes and frees the zone's
// emitters (Emitters). Caller: SetCurrentZone 0x004d5512.
#include "EqSoundManager.h"
#include "SoundObject.h"
#include "EmitterManager.h"
#include "SoundEmitter.h"
void EqSoundManager::ReleaseZoneSpecificEmitters()   // 0x004d6031
{
    if(Disabled) return;
    int i = 0;
    if(EmitterCount > 0) {
        do {
            EmitterMgr->Remove(Emitters[i]); // 0x005508fb
            Emitters[i]->Release(); // 0x0054efb2
            i++;
        } while(i < EmitterCount);
    }
    EmitterCount = 0;
}
