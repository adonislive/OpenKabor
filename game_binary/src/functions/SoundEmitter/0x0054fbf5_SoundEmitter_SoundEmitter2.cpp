#include "SoundEmitter.h"

// 0x0054fbf5 SoundEmitter::SoundEmitter, the music emitter
// SEH constructor, member function, 3 stack params (RET 12): SoundObject() 0x0054ef7f, Init 0x0054fc48, the vtable
// 0x0054fbf5
SoundEmitter::SoundEmitter(EmitterManager* emitterMgr, MusicManager* musicMgr, int musicId)   // Mac's parameters
{
    Init(); // 0x0054fc48
    MusicMgr = musicMgr;
    EmitterMgr = emitterMgr;
    MusicId = musicId;
}
