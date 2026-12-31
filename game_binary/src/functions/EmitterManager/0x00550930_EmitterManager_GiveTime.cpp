// 0x00550930 EmitterManager::GiveTime
#include "EmitterManager.h"
#include "SoundEmitter.h"
void EmitterManager::GiveTime()   // 0x00550930
{
    SoundEmitter* p = Head;
    while (p) {
        p->GiveTime(); // 0x0054fd50
        p = p->Next;
    }
}
