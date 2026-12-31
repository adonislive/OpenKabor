#include "CButtonWnd.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "COptionsWnd.h"
#include "CSliderWnd.h"
#include "CLabel.h"
#include "CListWnd.h"
#include "CComboWnd.h"
extern "C" float g_0x005e60d0; // best guess: null_3E800000h_005e60d0; C, decided for this address
extern "C" float g_0x005e60d4;  // best guess: null_3F000000h_005e60d4
extern "C" float g_0x005e60d8;  // best guess: null_3F800000h_005e60d8
extern "C" float g_0x005e60e0;  // best guess: null_40800000h_005e60e0
extern "C" float g_0x005e60e4;  // best guess: null_40C00000h_005e60e4
extern "C" float g_0x005e60e8;  // best guess: null_41000000h_005e60e8
extern int g_0x00798ae0; // best guess: DrawTheSky_SkyLayers
extern int g_0x00798ae4; // best guess: g_particleDetailLevel
extern int g_0x00798ae8; // best guess: LevelofDetail
extern int g_0x00798af8; // best guess: ShowNPCNamesGUIButtonBoolean
#include "CXWndManager.h"
// 0x0042bba3 COptionsWnd_DisplayPageWndNotification
#include "Interlocked.h"

extern "C" {
    void setLOD(int);          // 0x004fff53; setLOD (cdecl)

    extern float g_0x00798acc;
    extern int g_0x00798b28;
    extern float g_0x007f6f6c;
    extern float g_0x007f6f70;
    extern float g_0x007f6f74;
    extern int g_0x00799660;
    extern float g_0x005e60cc;
    extern float g_0x005e60dc;
    // g_0x005e6200: read as 0.01f (data placement: the literal sits at 0x005e6200)
    // g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)
    extern int g_0x005e6208;
}

#include "CXStr.h"
#include "CDisplay.h"



#include "CEverQuest.h"




#include "CVideoModesWnd.h"
#include "EQMisc.h"   // g_PCNames
int COptionsWnd::DisplayPageWndNotification(CXWnd* wnd, unsigned int notif, void* data)   // 0x0042bba3
{
    if (notif == 1) {
        if (wnd == PCNamesCheckbox) {
            if (PCNamesCheckbox->Checked != 0) {
                g_PCNames = 1;
                g_pDisplay->TurnCharacterNameSpritesOn(); // 0x004b143b
            } else {
                g_PCNames = 0;
                g_pDisplay->TurnCharacterNameSpritesOff(); // 0x004b1471
            }
        } else if (wnd == NPCNamesCheckbox) {
            if (NPCNamesCheckbox->Checked != 0) {
                g_0x00798af8 = 1;
                g_pDisplay->TurnNPCNameSpritesOff(); // 0x004b14a4
            } else {
                g_0x00798af8 = 0;
                g_pDisplay->TurnNPCNameSpritesOn(); // 0x004b14da
            }
        } else if (wnd == LevelOfDetailCheckbox) {
            if (LevelOfDetailCheckbox->Checked != 0) {
                g_LevelOfDetail = 1;   // 0x00798ae8
                setLOD(1);   // 0x004fff53
            } else {
                g_LevelOfDetail = 0;   // 0x00798ae8
                setLOD(0);   // 0x004fff53
            }
        } else if (wnd == VideoModesButton) {
            g_pVideoModesWnd->Activate(); // 0x0043b943
        } else if (wnd == ParticleDensityCombobox) {
            if ((int)data == 0) g_ParticleDensity = 0;   // 0x00798ae4
            else if ((int)data == 1) g_ParticleDensity = 1;   // 0x00798ae4
            else if ((int)data == 2) g_ParticleDensity = 2;   // 0x00798ae4
            else if ((int)data == 3) g_ParticleDensity = 3;   // 0x00798ae4
            g_pDisplay->SetPCloudDensity(g_ParticleDensity); // 0x00798ae4; 0x004a9507
        } else if (wnd == SkyCombobox) {
            if ((int)data == 0) {
                g_Sky = 0;   // 0x00798ae0
                g_pDisplay->SkyMode = 0;
            } else if ((int)data == 1) {
                g_Sky = 1;   // 0x00798ae0
                g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
                g_pDisplay->SetSkyLayer(0); // 0x004b17fa
            } else if ((int)data == 2) {
                g_Sky = 2;   // 0x00798ae0
                g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
                g_pDisplay->SetSkyLayer(1); // 0x004b17fa
            }
        } else if (wnd == SpellParticlesDensityCombobox) {
            if ((int)data == 0) g_SpellParticleDensity = g_0x005e60cc;   // 0x007f6f6c
            else if ((int)data == 1) g_SpellParticleDensity = g_0x005e60d0;   // 0x007f6f6c
            else if ((int)data == 2) g_SpellParticleDensity = g_0x005e60d4;   // 0x007f6f6c
            else if ((int)data == 3) g_SpellParticleDensity = g_0x005e60d8;   // 0x007f6f6c
        } else if (wnd == SpellParticlesNearClipCombobox) {
            if ((int)data == 0) g_SpellParticleNearClipPlane = g_0x005e60dc;   // 0x007f6f74
            else if ((int)data == 1) g_SpellParticleNearClipPlane = g_0x005e60e0;   // 0x007f6f74
            else if ((int)data == 2) g_SpellParticleNearClipPlane = g_0x005e60e4;   // 0x007f6f74
            else if ((int)data == 3) g_SpellParticleNearClipPlane = g_0x005e60e8;   // 0x007f6f74
        }
    } else if (notif == 0xd) {
        if (wnd == GammaSlider) {
            int val = (int)data * 100 / 7;
            CXStr str;
            ((CXStr*)(&str.rep))->PrintString("%d %c", val, 0x25);   // 0x005fdc6c
            if ((int)GammaValueLabel)
                GammaValueLabel->SetWindowTextA(str);
            float f = (float)((int)data + 1);
            g_pDisplay->SetGammaCorrection( // 0x004a94f5
                (g_Gamma = f) * 0.25f + 0.5f);   // 0x00798acc; 0x005e60ec, 0x005e620c
        } else if (wnd == ClipPlaneSlider) {
            int val = (int)data * 100 / 20;
            CXStr str;
            ((CXStr*)(&str.rep))->PrintString("%d %c", val, 0x25);   // 0x005fdc6c
            if ((int)ClipPlaneValueLabel)
                ClipPlaneValueLabel->SetWindowTextA(str);
            g_ClipPlane = (int)data;   // 0x00798b28
            *(float*)&g_0x00799660 = (float)(int)data * *(float*)&g_0x005e6208;
            if (*(float*)&g_0x00799660 < (0.1f))
                *(float*)&g_0x00799660 = (0.1f);
            g_pEverQuest->saveOptions2(); // 0x00536b25
        } else if (wnd == FadeDelaySlider) {
            int scaled = (int)data * 500;
            float v = (float)(int)data * 0.5f;   // 0x005e60ec
            CXStr str;
            ((CXStr*)(&str.rep))->PrintString("%.1f",   // 0x005fc248
                (double)v);
            if ((int)FadeDelayValueLabel)
                FadeDelayValueLabel->SetWindowTextA(str);
            g_pCXWndManager->SetGlobalFadeDelay(scaled); // 0x00809db4; 0x005a1110
        } else if (wnd == FadeDurationSlider) {
            int scaled = ((int)data + 1) * 500;
            float half = 0.5f;   // 0x005e60ec
            float v = (float)(int)data * half;
            v += half;
            CXStr str;
            ((CXStr*)(&str.rep))->PrintString("%.1f",   // 0x005fc248
                (double)v);
            if ((int)FadeDurationValueLabel)
                FadeDurationValueLabel->SetWindowTextA(str);
            g_pCXWndManager->SetGlobalFadeDuration(scaled); // 0x00809db4; 0x005a1050
        } else if (wnd == WindowAlphaSlider) {
            unsigned char a = (unsigned char)((int)data + 0x1a);
            CXStr str;
            int pct = ((int)data + 0x1a) * 100 / 255;
            ((CXStr*)(&str.rep))->PrintString("%d %c", pct, 0x25);   // 0x005fdc6c
            if ((int)WindowAlphaValueLabel)
                WindowAlphaValueLabel->SetWindowTextA(str);
            g_pCXWndManager->SetGlobalAlpha(a); // 0x00809db4; 0x005a11d0
        } else if (wnd == FadeToAlphaSlider) {
            CXStr str;
            int pct = (int)data * 100 / 255;
            ((CXStr*)(&str.rep))->PrintString("%d %c", pct, 0x25);   // 0x005fdc6c
            if ((int)FadeToAlphaValueLabel)
                FadeToAlphaValueLabel->SetWindowTextA(str);
            g_pCXWndManager->SetGlobalFadeToAlpha((int)data); // 0x00809db4; 0x005a1290
        } else if (wnd == SpellParticlesOpacitySlider) {
            float f = (float)(int)data * (0.01f);
            CXStr str;
            ((CXStr*)(&str.rep))->PrintString("%d %c", (int)data, 0x25);   // 0x005fdc6c
            if ((int)SpellParticlesOpacityValueLabel)
                SpellParticlesOpacityValueLabel->SetWindowTextA(str);
            g_SpellParticleOpacity = f;   // 0x007f6f70
        }
    }
    g_pEverQuest->saveOptions(); // 0x0053698a
    return 0;
}
