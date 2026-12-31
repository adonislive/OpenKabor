// 0x004d6793 EqMobileEmitter_SetWave
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
#include "EqSoundManager.h"
#include "SoundEmitter.h"
#include "EqMobileEmitter.h"
void EqMobileEmitter::SetWave(int wave, char* name)   // 0x004d6793
{
    if (SoundMgr->Disabled) return;
    strcpy(Emitter->Name, name);  // 0x005c63c0
    if (!wave) {
        Emitter->SetAsset(0);   // 0x00550049
    } else {
        Emitter->SetAsset(SoundMgr->WaveGet(wave));   // 0x00550049; 0x004d5245 (the wave slot's asset)
    }
}
