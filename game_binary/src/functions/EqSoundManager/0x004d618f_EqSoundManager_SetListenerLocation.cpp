extern const double g_0x005e8c88;   // 0x005e8c88 .rdata 0.012271846303085117 (const: the binary holds it in .rdata; defined in EqSoundManager_data.cpp)

// 0x004d618f EqSoundManager_SetListenerLocation
#include "EqSoundManager.h"
#include "SoundManager.h"
void EqSoundManager::SetListenerLocation(float a, float b, float c, float d)   // 0x004d618f
{
    if(Disabled) return;
    SoundMgr->SetListenerLocation(a, b, -c, (float)(d * g_0x005e8c88));   // 0x0054eae2
}
