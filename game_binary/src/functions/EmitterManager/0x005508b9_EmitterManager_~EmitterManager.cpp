// 0x005508b9 EmitterManager::~EmitterManager (Mac, PPC, MMOBUGS; our earlier name CleanupSoundObjects): it releases each emitter
// on its list
#include "EmitterManager.h"
#include "SoundEmitter.h"
EmitterManager::~EmitterManager()   // 0x005508b9
{
    if (Head == 0) return;
    SoundEmitter* next;
    do {
        next = Head->Next;
        Head->Release(); // 0x0054efb2
        Head = next;
    } while (Head != 0);
}
