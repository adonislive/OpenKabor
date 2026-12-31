#include "EQGfx_Dx8.h"   // t3dSetRadialFloraCenter, t3dSetRadialFloraRadius
#include "CDisplay.h"

// 0x004b1fd2 CDisplay_hideGrassObjects
// MMOBUGS's list (EQClasses.cpp:3673, right after PlayerDistance 0x004b1f80, as here), Mac (__ZN8CDisplay16hideGrassObjectsEv)
// and PPC (hideGrassObjects__8CDisplayFv) name it; ours was InitializeGrassRendering. It sets the flora centre and radius to
// 0: no grass is drawn.
// 0x004b1fd2
void CDisplay::hideGrassObjects() {
    t3dSetRadialFloraCenter(0.0f, 0.0f, 0.0f);   // 0x007f992c
    t3dSetRadialFloraRadius(0.0f);   // 0x007f9930
}
