// 0x005508fb EmitterManager::Remove
#include "EmitterManager.h"
#include "SoundEmitter.h"
void EmitterManager::Remove(SoundEmitter* target)   // 0x005508fb
{
    SoundEmitter** prev = &Head;
    SoundEmitter* node = *prev;
    while (node) {
        if (node == target) {
            *prev = node->Next;
            node->Next = 0;
            node->Release(); // 0x0054efb2
            Count--;
            return;
        }
        prev = &node->Next;
        node = *prev;
    }
}
