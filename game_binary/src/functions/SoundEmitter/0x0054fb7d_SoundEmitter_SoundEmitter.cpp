#include "SoundManager.h"
#include "SoundEmitter.h"

// 0x0054fb7d SoundEmitter::SoundEmitter, the wave emitter
// SEH ctor, member function, 3 stack params: SoundObject() 0x0054ef7f, the vtable, Init 0x0054fc48
// 0x0054fb7d
SoundEmitter::SoundEmitter(EmitterManager* emitterMgr, SoundAsset* asset, int poolNumber)   // Mac's parameters
{
    Init(); // 0x0054fc48
    PoolNumber = poolNumber;
    EmitterMgr = emitterMgr;
    Asset = asset;
    if (asset) {
        ((SoundObject*)(asset))->AddRef(); // 0x00554f63 (SoundAsset is only declared in this file)
    }
}
