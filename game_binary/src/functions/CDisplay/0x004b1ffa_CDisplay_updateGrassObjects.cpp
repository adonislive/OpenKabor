extern int g_0x007cf270; // best guess: g_grassRenderDistance
#include "EQGfx_Dx8.h"   // t3dSetRadialFloraCenter, t3dSetRadialFloraRadius
#include "CDisplay.h"
#include "EQMisc.h"   // g_ShowGrass
// 0x004b1ffa CDisplay_updateGrassObjects
// MMOBUGS's list (EQClasses.cpp:3676), Mac (__ZN8CDisplay18updateGrassObjectsEv) and PPC (updateGrassObjects__8CDisplayFv)
// name it; ours was UpdateGrassRenderingPosition. While grass is on (g_ShowGrass 1) it centres the flora on the camera, with
// the grass radius.

// 0x004b1ffa
void CDisplay::updateGrassObjects() {
    if (g_ShowGrass == 1) {
        int dd = RenderContext;
        t3dSetRadialFloraCenter(   // 0x007f992c
            -*(float*)(dd + 0x1ac),
            -*(float*)(dd + 0x1b0),
            -*(float*)(dd + 0x1b4));
        t3dSetRadialFloraRadius(*(float*)&g_0x007cf270);   // 0x007f9930
    }
}
