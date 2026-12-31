
// 0x0054ec05 SoundManager::ReturnInstance (MMOBUGS; our earlier name AddSoundObjectToList): puts a free sample back in its pool
#include "SoundManager.h"
#include "AudioObject.h"

void SoundManager::ReturnInstance(AudioObject* obj)   // 0x0054ec05
{
    obj->AddRef(); // 0x00554f63
    switch (obj->GetType()) {   // AudioObject vtable slot 6
    case 0: {
        int pool = obj->PoolNumber;
        AudioObject** p = &PoolsFlat[pool];
        obj->Next = *p;
        *p = obj;
        break;
    }
    case 1: {
        int pool = obj->PoolNumber;
        AudioObject** p = &Pools3D[pool];
        obj->Next = *p;
        *p = obj;
        break;
    }
    case 2:
        obj->Next = 0;
        MidiInstance = (MidiHandler*)obj;
        break;
    }
}
