// 0x004d6526 EqSoundManager_EmitterAdd
// SEH frame from new+ctor. this=EBX, emitter=ESI, asset=EDI.

char* __cdecl Util_Stristr(char* haystack, char* needle);   // definer's C++ declaration; 0x00556149

#include "EqSoundManager.h"
#include "EqEmitterData.h"

// 0x004d6526 EqSoundManager_EmitterAdd
#include "SoundObject.h"
#include "MusicManager.h"
#include "SoundAsset.h"
#include "EmitterManager.h"
#include "SoundEmitter.h"
// It takes EqEmitterData*, as Mac, PPC and MMOBUGS declare it (ours took int*); it reads the row's fields by name.
void EqSoundManager::EmitterAdd(EqEmitterData* emitter)   // 0x004d6526
{
    if (Disabled)
        return;
    char *emitName = emitter->Name;
    SoundAsset* asset = GetAsset(emitName); // 0x004d5ea6
    if (!asset)
        return;
    SoundEmitter* newEmit;
    if (Util_Stristr(emitName, ".mp3") || Util_Stristr(emitName, ".xmi")) {  // 0x00556149; 0x00608c70; 0x00608c68
        int counter = GetMusicId(); // 0x004d5050
        MusicMgr->Set( // 0x00550af8
            counter, asset, emitter->SequenceNumber,
            emitter->LoopCount,
            (int)(emitter->Radius + 10000.0f),
            emitter->FadeInTime, 0x5DC,
            emitter->FadeOutTime, (asset->GetType() == 2)); // 0x0054f95c
        newEmit = new SoundEmitter(EmitterMgr,
            MusicMgr, counter);   // 0x0054fbf5
    } else {
        newEmit = new SoundEmitter(EmitterMgr, asset, 2);   // 0x0054fb7d
    }
    ((SoundObject*)asset)->Release(); // 0x0054efb2
    if (!newEmit)
        return;
    newEmit->Volume = emitter->Volume;
    newEmit->EffectsLevel = emitter->EffectsLevel;
    newEmit->FadeInTime = emitter->FadeInTime;
    newEmit->FadeOutTime = emitter->FadeOutTime;
    newEmit->LoopCount = emitter->LoopCount;
    newEmit->X = emitter->X;
    newEmit->Y = emitter->Y;
    newEmit->Z = -emitter->Z;   // sound space: the row's Z negated
    newEmit->MinDistance = emitter->MinDistance;
    newEmit->MaxDistance = emitter->MaxDistance;
    newEmit->Scatter = emitter->Scatter;
    newEmit->Radius = emitter->Radius;
    newEmit->MinDelay = emitter->MinDelay;
    newEmit->MaxDelay = emitter->MaxDelay;
    newEmit->RequiredEnvState = emitter->RequiredEnvState;
    newEmit->RequiredTimeOfDay = emitter->RequiredTimeOfDay;
    int count = EmitterCount;
    Emitters[count] = newEmit;
    EmitterCount++;
    EmitterMgr->Add(newEmit); // 0x005508dc
}
