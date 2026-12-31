// 0x00550949 EmitterManager::GetEffectsLevel (MMOBUGS; our earlier label SoundEmitter::GetSoundPitchValue): the value
// reaches AIL_set_3D_sample_effects_level 0x005e3370, not a pitch
#include "EmitterManager.h"
float EmitterManager::GetEffectsLevel()   // 0x00550949
{
    return EffectsLevel;
}
