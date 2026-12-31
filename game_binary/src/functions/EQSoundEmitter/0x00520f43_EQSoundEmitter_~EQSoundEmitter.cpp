// 0x00520f43 EQSoundEmitter::~EQSoundEmitter (Mac name
// its list head was globals.h's pinstEQSoundEmitter macro)

#include "EQSoundEmitter.h"

EQSoundEmitter::~EQSoundEmitter()
{
    EQSoundEmitter* p = prev;
    if (p != 0) {
        if (next != 0) {
            p->next = next;
            next->prev = prev;
            return;
        }
    }
    if (prev == 0) {
        if (next != 0) {
            next->prev = 0;
            top = next;
            return;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        top = 0;
    }
}
