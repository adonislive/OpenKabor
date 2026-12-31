
// 0x004d6234 EqSoundManager_UpdateEmitterStates
// MMOBUGS (EQClasses.cpp:4657) and PPC (UpdateEmitterStates__14EqSoundManagerFv) name it; Mac has none. Ours was Enable2. It
// turns each emitter on or off for the environment and time of day, and the rain and wind emitters for the weather. Callers:
// the listener and EmitterSet setters (0x004d610b, 0x004d6137, 0x004d6163, 0x004d61c8, 0x004d61e0, 0x004d61f8, 0x004d621c).

#include "EqSoundManager.h"
#include "SoundEmitter.h"
void EqSoundManager::UpdateEmitterStates()   // 0x004d6234
{
    if (Disabled != 0) return;

    int i = 0;
    if (EmitterCount > 0) {
        do {
            SoundEmitter* emitter = Emitters[i];
            bool off = false;
            if (emitter->RequiredEnvState != 0 && emitter->RequiredEnvState != EnvState) off = true;
            if (emitter->RequiredTimeOfDay != 0 && emitter->RequiredTimeOfDay != TimeOfDay) off = true;
            emitter->Enable(!off); // 0x00550083
            i++;
        } while (i < EmitterCount);
    }

    RainEmitter->Enable((Raining != 0 && Indoors == 0) ? 1 : 0); // 0x00550083
    WindEmitter->Enable((Windy != 0 && Indoors == 0) ? 1 : 0); // 0x00550083
}
