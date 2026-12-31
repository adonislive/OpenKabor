// 0x005508dc EmitterManager::Add
#include "EmitterManager.h"
#include "SoundEmitter.h"
#include "SoundManager.h"
void EmitterManager::Add(SoundEmitter* emitter)   // 0x005508dc
{
    emitter->Next = Head;
    Head = emitter;
    emitter->AddRef(); // 0x00554f63
    Count++;
}
