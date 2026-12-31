// 0x004d6744 EqMobileEmitter_~EqMobileEmitter
#include "EqSoundManager.h"
#include "EmitterManager.h"
#include "SoundEmitter.h"
#include "EqMobileEmitter.h"
EqMobileEmitter::~EqMobileEmitter()   // 0x004d6744
{
    if (!SoundMgr->Disabled) {
        SoundMgr->EmitterMgr->Remove(Emitter); // 0x005508fb
        Emitter->Release(); // 0x0054efb2
        Emitter = 0;
    }
}
