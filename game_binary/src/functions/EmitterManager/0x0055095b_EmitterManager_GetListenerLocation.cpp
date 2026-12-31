// 0x0055095b EmitterManager::GetListenerLocation (MMOBUGS, as SoundManager::GetListenerLocation 0x0054eb82; our earlier name
// GetListenerPosition, labelled on SoundObject)
#include "EmitterManager.h"
#include "SoundManager.h"
void EmitterManager::GetListenerLocation(float* x, float* y, float* z, float* angle)   // 0x0055095b
{ SoundMgr->GetListenerLocation(x, y, z, angle); } // 0x0054eb82
