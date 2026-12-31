// 0x0054eb82 SoundManager::GetListenerLocation
#include "SoundManager.h"
// 0x0054eb82
void SoundManager::GetListenerLocation(float* px, float* py, float* pz, float* pangle)   // 0x0054eb82 (each output may be 0)
{
    if (px) *px = ListenerX;
    if (py) *py = ListenerY;
    if (pz) *pz = ListenerZ;
    if (pangle) *pangle = ListenerAngle;
}
