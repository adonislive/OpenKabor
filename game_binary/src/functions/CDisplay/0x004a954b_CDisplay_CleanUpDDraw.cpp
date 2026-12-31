#include "EQPlayer.h"
#include <string.h>  // memset (the real C runtime header)
extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_
extern int g_0x0063d3a8; // best guess: EQ_POINTER_FONT_ARIAL10
extern int g_0x0063d3ac; // best guess: EQ_POINTER_FONT_ARIAL12
extern int g_0x0063d3b0; // best guess: EQ_POINTER_FONT_ARIAL14
extern int g_0x0063d3b4; // best guess: EQ_POINTER_FONT_ARIAL15
extern int g_0x0063d3b8; // best guess: EQ_POINTER_FONT_ARIAL16
extern int g_0x0063d6c0; // best guess: ViewActor
#include "EQMissile.h"
extern int g_0x007f94f0; // best guess: pCamActor_
#include "CEQSuiteTextureLoader.h"
// 0x004a954b CDisplay_CleanUpDDraw
// Zeal's hook (CDisplayCleanUpDDraw, directx.cpp:162) and MMOBUGS (eqgame.h:609) at this address, Mac
// (__ZN8CDisplay12CleanUpDDrawEv) and PPC (CleanUpDDraw__8CDisplayFv) name it as our code does. The label was the address
// name CDisplay::g_0x004a954b, with a register note: member function, ECX=this kept in ESI, EBX holds zero.

#include "CDisplay.h"
extern "C" unsigned char g_0x008092d8;          // is_new_ui (byte)

extern int g_0x0063d3bc;

extern "C" int g_0x007f94f4;



struct CEQSuiteTextureLoader_l {
};

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
#include "EQGfx_Dx8.h"   // t3dDestroyCamera, t3dDestroyRenderContext, t3dDestroyPalette, ...
extern "C" CEQSuiteTextureLoader_l g_0x00630398[];   // 0x00630398


// 0x004a954b
void CDisplay::CleanUpDDraw()
{
    int zero = 0;

    WorldDisplayStarted = zero;
    DirectDrawInitialized = zero;
    ParticleSystemOn = zero;
    if (Camera) {
        t3dDestroyCamera(Camera, 1);   // 0x007f9950
    }
    Camera = zero;

    if (g_bNewUI) {
        ((CEQSuiteTextureLoader*)((g_0x00630398)))->UnloadAllTextures(); // 0x004198b5; 0x00630398
        CleanUpNewUI(); // 0x004a73cf
    }

    if (World) {
        if (RenderContext) {
            t3dDestroyRenderContext(World, RenderContext);   // 0x007f9964
        }
        RenderContext = zero;
        if (Palette) {
            t3dDestroyPalette(World, Palette);   // 0x007f9958
        }
        Palette = zero;
        g_pEverQuest->DelOverlays(); // 0x00545243
        t3dDestroyWorld(World);   // 0x007f9970
        World = zero;
    }

    void (__cdecl *delFont)(int) = t3dDestroyFont;   // 0x007f9918
    if (g_FontArial10) { delFont(g_FontArial10); g_FontArial10 = zero; }   // 0x0063d3a8
    if (g_FontArial12) { delFont(g_FontArial12); g_FontArial12 = zero; }   // 0x0063d3ac
    if (g_FontArial14) { delFont(g_FontArial14); g_FontArial14 = zero; }   // 0x0063d3b0
    if (g_FontArial15) { delFont(g_FontArial15); g_FontArial15 = zero; }   // 0x0063d3b4
    if (g_FontArial16) { delFont(g_FontArial16); g_FontArial16 = zero; }   // 0x0063d3b8
    if (g_FontArial20) { delFont(g_FontArial20); g_FontArial20 = zero; }   // 0x0063d3bc

    if (g_bNewUI) {
        t3dDestroyFontManager();   // 0x007f9bf0
    }
    t3dReleaseDevice();   // 0x007f9aa4

    g_pSelf = (EQPlayer*)zero;
    g_pTarget = (EQPlayer*)zero;
    g_0x007f94f0 = zero;
    g_0x007f94f4 = zero;
    ViewActor = zero;   // 0x0063d6c0
    g_0x0063be88 = zero;
    g_pControlledPlayer = (EQPlayer*)zero;
    g_pModelPlayer = (EQPlayer*)zero;
    g_pControlledMissile = (EQMissile*)zero;
    g_pMerchant = (EQPlayer*)zero;
    g_pBanker = (EQPlayer*)zero;
    g_pCorpse = (EQPlayer*)zero;
    g_pGMSpawn = (EQPlayer*)zero;

    TorchLight = zero;
    MagicTorchLight = zero;
    SmallLanternLight = zero;
    LargeLanternLight = zero;
    SmallMagicLight = zero;
    LargeMagicLight = zero;
    CandleLight = zero;
    MyLightDefinition = zero;
    Unknown2850 = zero;

    memset(Unknown013C, zero, 0x2710);  // 0x005c6810

    Unknown284C = (short)zero;
    if (Unknown0138) {
        t3dFreeMemory(Unknown0138);   // 0x007f99a8
        Unknown0138 = zero;
    }
    NearbyActorsTime = zero;
    Unknown2898 = zero;
    t3dParticleSystemDestroy();   // 0x007f9c18
}
