// 0x004d6766 EqMobileEmitter_Move
#include "SoundEmitter.h"
#include "EqSoundManager.h"
#include "EqMobileEmitter.h"
// 0x004d6766
void EqMobileEmitter::Move(float x, float y, float z)   // 0x004d6766 (sound space: callers pass the game's Y, X, Z; Z is negated here)
{
    if (SoundMgr->Disabled) return;
    Emitter->Move(x, y, -z); // 0x0054ffeb
}
