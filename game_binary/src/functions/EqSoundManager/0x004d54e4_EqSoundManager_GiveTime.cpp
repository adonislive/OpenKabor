// 0x004d54e4 EqSoundManager_GiveTime
#include "EqSoundManager.h"
#include "Mp3Manager.h"
#include "MusicManager.h"
#include "EmitterManager.h"
#include "SoundManager.h"
void EqSoundManager::GiveTime()   // 0x004d54e4
{
    if(Disabled) return;
    if(Mp3Mgr) Mp3Mgr->GiveTime(); // 0x00550234
    EmitterMgr->GiveTime(); // 0x00550930
    MusicMgr->GiveTime(); // 0x005509ae
    SoundMgr->GiveTime(); // 0x0054ea88
}
