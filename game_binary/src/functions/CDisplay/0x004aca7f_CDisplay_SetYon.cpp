// 0x004aca7f CDisplay_SetYon

#include "CDisplay.h"

// 0x004aca7f
void CDisplay::SetYon(float newRenderDistance) {
    YonClip = newRenderDistance;
    ChangeVideoMode(1);
}
