#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dDestroyPointLight

// 0x004af61f CDisplay_DeleteLight

// 0x004af61f
void CDisplay::DeleteLight(int lightId) {
    if (WorldDisplayStarted && lightId && World)
        t3dDestroyPointLight(World, lightId);   // 0x007f9960
}
