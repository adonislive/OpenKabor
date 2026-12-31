
// 0x0054f548 Audio3DSample::GetType (Mac Wave3dInstance::GetType), with SoundManager::ReturnTrueOr1 folded on it (below)
#include "Audio3DSample.h"   // Audio3DSample's slot 6 (Mac Wave3dInstance::GetType: 1)
// 0x0054f548
InstanceType Audio3DSample::GetType()   // 0x0054f548 (Audio3DSample vtable 0x005e8e48 slot 6, the primary name since)
{
    return (InstanceType)1;
}

#include "SoundManager.h"
int SoundManager::ReturnTrueOr1()   // the same code (return 1), folded -- its callers (HandleWorldMessage, AllowedToAttack, PreInitEverQuest) keep this name (compiler_generated.txt fold line)
{
    return 1;
}
