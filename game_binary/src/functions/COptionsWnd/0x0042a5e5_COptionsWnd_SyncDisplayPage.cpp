#include "CXWndManager.h"
#include "CSliderWnd.h"
#include "CButtonWnd.h"
#include "CComboWnd.h"
#include "COptionsWnd.h"
#include "EQMisc.h"   // g_PCNames
extern "C" {
    extern "C++" int g_0x00798af8; extern "C++" int g_0x00798ae8;  // g_0x00798ae8 was C, in the extern "C" block (g_0x00798af8 was C, in the extern "C" block)
    extern "C++" int g_0x00798ae0; extern "C++" int g_0x00798ae4; extern float g_0x00798acc;  // g_0x00798ae0 was C, in the extern "C" block (g_0x00798ae4 was C, in the extern "C" block)
    extern float g_0x007f6f74; extern float g_0x007f6f6c; extern float g_0x007f6f70;
    extern float g_0x005e60dc; extern float g_0x005e60e0; extern float g_0x005e60e4; extern float g_0x005e60e8;
    extern float g_0x005e60cc; extern float g_0x005e60d0; extern float g_0x005e60d4; extern float g_0x005e60d8;
    extern int g_0x00798b28;
}
__int64 __cdecl RoundFloat(float value);   // definer's C++ declaration; 0x00429767
// 0x0042a5e5 COptionsWnd::SyncDisplayPage: the display page's controls from the current settings
void COptionsWnd::SyncDisplayPage() {
    if (PCNamesCheckbox) PCNamesCheckbox->SetCheck(g_PCNames == 1); // 0x00595790
    if (NPCNamesCheckbox) NPCNamesCheckbox->SetCheck(g_0x00798af8 == 1); // 0x00595790
    if (LevelOfDetailCheckbox) LevelOfDetailCheckbox->SetCheck(g_LevelOfDetail == 1); // 0x00798ae8; 0x00595790
    if (SkyCombobox) {
        switch (g_Sky) {   // 0x00798ae0
        case 0: SkyCombobox->SetChoice(0); break; // 0x005a1860
        case 1: SkyCombobox->SetChoice(1); break; // 0x005a1860
        case 2: SkyCombobox->SetChoice(2); break; // 0x005a1860
        default: SkyCombobox->SetChoice(0); break; // 0x005a1860
        }
    }
    if (SpellParticlesNearClipCombobox) {
        if (g_SpellParticleNearClipPlane <= g_0x005e60dc) SpellParticlesNearClipCombobox->SetChoice(0); // 0x007f6f74; 0x005a1860
        else if (g_SpellParticleNearClipPlane <= g_0x005e60e0) SpellParticlesNearClipCombobox->SetChoice(1); // 0x007f6f74; 0x005a1860
        else if (g_SpellParticleNearClipPlane <= g_0x005e60e4) SpellParticlesNearClipCombobox->SetChoice(2); // 0x007f6f74; 0x005a1860
        else if (g_SpellParticleNearClipPlane > g_0x005e60e8) SpellParticlesNearClipCombobox->SetChoice(3); // 0x007f6f74; 0x005a1860
        else SpellParticlesNearClipCombobox->SetChoice(3); // 0x005a1860
    }
    if (SpellParticlesDensityCombobox) {
        if (g_SpellParticleDensity <= g_0x005e60cc) SpellParticlesDensityCombobox->SetChoice(0); // 0x007f6f6c; 0x005a1860
        else if (g_SpellParticleDensity <= g_0x005e60d0) SpellParticlesDensityCombobox->SetChoice(1); // 0x007f6f6c; 0x005a1860
        else if (g_SpellParticleDensity <= g_0x005e60d4) SpellParticlesDensityCombobox->SetChoice(2); // 0x007f6f6c; 0x005a1860
        else if (g_SpellParticleDensity > g_0x005e60d8) SpellParticlesDensityCombobox->SetChoice(3); // 0x007f6f6c; 0x005a1860
        else SpellParticlesDensityCombobox->SetChoice(3); // 0x005a1860
    }
    if (ParticleDensityCombobox) {
        switch (g_ParticleDensity) {   // 0x00798ae4
        case 0: ParticleDensityCombobox->SetChoice(0); break; // 0x005a1860
        case 1: ParticleDensityCombobox->SetChoice(1); break; // 0x005a1860
        case 2: ParticleDensityCombobox->SetChoice(2); break; // 0x005a1860
        case 3: ParticleDensityCombobox->SetChoice(3); break; // 0x005a1860
        default: ParticleDensityCombobox->SetChoice(0); break; // 0x005a1860
        }
    }
    if (GammaSlider) { int v = (int)g_Gamma; GammaSlider->SetValue(v - 1); } // 0x00798acc; 0x005a6c70
    if (ClipPlaneSlider) ClipPlaneSlider->SetValue(g_ClipPlane); // 0x00798b28; 0x005a6c70
    int range = 500;
    if (FadeDelaySlider) { unsigned long v = g_pCXWndManager->GetGlobalFadeDelay(); FadeDelaySlider->SetValue(v / range); } // 0x00809db4; 0x005a11b0; 0x005a6c70
    if (FadeDurationSlider) { unsigned v = g_pCXWndManager->GetGlobalFadeDuration(); v -= range; FadeDurationSlider->SetValue(v / range); } // 0x00809db4; 0x005a10f0; 0x005a6c70
    { CSliderWnd** p = &WindowAlphaSlider; if (*p) { unsigned char v = g_pCXWndManager->GetGlobalAlpha(); (*p)->SetValue(v - 0x1a); } } // 0x00809db4; 0x005a1270; 0x005a6c70
    { CSliderWnd** p = &FadeToAlphaSlider; if (*p) { unsigned char v = g_pCXWndManager->GetGlobalFadeToAlpha(); (*p)->SetValue(v); } } // 0x00809db4; 0x005a1370; 0x005a6c70
    if (SpellParticlesOpacitySlider) { int v = RoundFloat(g_SpellParticleOpacity * 100.0); SpellParticlesOpacitySlider->SetValue(v); } // 0x00429767; 0x007f6f70; 0x005a6c70; 0x005e61f8
}
