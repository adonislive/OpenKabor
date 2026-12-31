// 0x004d67d3 EqMobileEmitter_SetNpcHeight
#include "EqSoundManager.h"
#include "SoundEmitter.h"
#include "EqMobileEmitter.h"
void EqMobileEmitter::SetNpcHeight(float height)   // 0x004d67d3
{
    if (SoundMgr->Disabled) return;
    if (!Emitter) return;
    { float h = height; h *= 0.5f; Emitter->MinDistance = h; }   // 0x005e60ec
    if (Emitter->MinDistance < 2.0f)   // 0x005e84e0
        Emitter->MinDistance = 2.0f;   // 0x005e84e0
    { float v = Emitter->MinDistance; v *= 24.0f; Emitter->MaxDistance = v; }   // 0x005e85dc
    Emitter->Radius = Emitter->MaxDistance;
}
