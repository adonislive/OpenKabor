// 0x0054ebb8 SoundManager::BorrowInstance (PPC, MMOBUGS; our earlier name getSoundObjectFromPool): the pair of ReturnInstance 0x0054ec05
// Source shape: case 1 returns null early (its own exit block after case 1's setup, between case 1 and case 0); case 0 keeps
//      the merged null.

#include "SoundManager.h"
#include "MidiHandler.h"
#include "AudioObject.h"

// 0x0054ebb8
AudioObject* SoundManager::BorrowInstance(InstanceType type, int index)   // 0x0054ebb8 (type 0 flat, 1 3D, 2 MIDI; index = the pool number)
{
    AudioObject** slot;
    AudioObject* obj;

    switch (type) {
    case 2:
        obj = MidiInstance;
        if (obj) { MidiInstance = 0; return obj; }
        return 0;
    case 1:
        slot = &Pools3D[index];
        obj = *slot;
        if (!obj) return 0;
        *slot = obj->Next; obj->Next = 0;
        return obj;
    case 0:
        slot = &PoolsFlat[index];
        obj = *slot;
        if (obj) { *slot = obj->Next; obj->Next = 0; return obj; }
        return 0;
    default:
        return 0;
    }
}
