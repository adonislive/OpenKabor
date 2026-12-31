#include "EqSoundManager.h"
// 0x004a5171 CDisplay::InitDDraw  (this=EDI, member function)

#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CDisplay.h"
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(
    const char*, const char*, const char*, char*, int, const char*);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);

extern "C" __declspec(dllimport) int __stdcall ShowCursor(int);   // 0x005e3288 ShowCursor
extern "C" __declspec(dllimport) int __stdcall SetCursor(int);   // 0x005e328c SetCursor
extern int g_0x00602608; // bitsPerPixel
extern int g_0x006028bc; // firstTime
extern int g_0x0063beb8; // deviceInfo index
extern int g_0x0063d3a8; // best guess: EQ_POINTER_FONT_ARIAL10
extern int g_0x0063d3ac; // best guess: EQ_POINTER_FONT_ARIAL12
extern int g_0x0063d3b0; // best guess: EQ_POINTER_FONT_ARIAL14
extern int g_0x0063d3b4; // best guess: EQ_POINTER_FONT_ARIAL15
extern int g_0x0063d3b8; // best guess: EQ_POINTER_FONT_ARIAL16
extern int g_0x0063d6c4; // useD3DTextureCompression
extern int g_0x00798af0; // targetWindowStyle
extern int g_0x00798b20; // everquest+376
extern int g_0x007cf264; // g_videoMode

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#define FDBG(s)     fdebug(s)   // 0x00564b10
#define FDBG2(s,a)  fdebug((s),(a))   // 0x00564b10

typedef int (__stdcall *PGPPS)(const char*, const char*, const char*, char*, int, const char*);


// The six t3d callbacks passed below, by symbol (were raw numbers: no relocation, so the link saw no reference)
extern "C" int __cdecl FlyCamCallBack(int*, int, int);   // 0x0049c215 (EQBBoard/)
extern "C" int __cdecl SpriteCallBack(int*, int, int);   // 0x0049c251 SpriteCallBack
extern "C" int __cdecl AIStubCallback(int*, int, int);   // 0x0049c23a
extern "C" int __cdecl SpriteCallBack2(int*, int, int);   // 0x0049c2ed
extern "C" int __cdecl LadderCallBack(int*, int, int);   // 0x0049c341
extern "C" int __cdecl TreeCallBack(int*, int, int);   // 0x0049c388

struct T3dg {
    char         pad0[0x7a20];
    unsigned int m_7a20;
    unsigned int pad1;
    unsigned int m_7a28;
    unsigned int m_7a2c;
    unsigned int m_7a30;
};
extern "C" T3dg *g_0x007f97d0;   // t3dgGlobals ptr
extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int g_0x00799770;  // languageId
extern int       g_0x0063d3bc;
extern "C" float g_0x00798acc;   // lighting intensity

#include "CEverQuest.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
#include "EQGfx_Dx8.h"   // t3dParticleSystemCreate, t3dInitializeDevice, t3dSetColorKey, ...
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
extern "C" char g_0x0063bee8[];   // 0x0063bee8
extern "C" char strings_LoadScreenUp[];   // 0x00604140



// 0x004a5171
void CDisplay::InitDDraw()
{

    char *p;
    PGPPS fp;
    char cz = 0;

    ShowCursor(0);            // ShowCursor(0); 0x005e3288
    SetCursor(0);            // SetCursor(0); 0x005e328c
    this->LuclinModelsEnabled = 0;
    FDBG(strings_LoadScreenUp + 520);   // 0x00604348
    if (t3dParticleSystemCreate() < 0) {   // 0x007f9c14
        FDBG(strings_LoadScreenUp + 484);   // 0x00604324
    } else {
        this->ParticleSystemOn = 1;
    }

    if (g_bNewUI != cz) {
        g_0x007f97d0->m_7a28 = 0x2a;
        g_0x007f97d0->m_7a2c = 0x2a;
        g_0x007f97d0->m_7a30 = 0;
        char configBuffer[32];
        fp = GetPrivateProfileStringA;
        fp("VideoMode", "Width", "*NULL*", configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fea54; 0x005fea4c; 0x005fbec0; 0x005fb6d8
        if (configBuffer[0] != '*') {
            g_0x007f97d0->m_7a28 = atoi(configBuffer);  // 0x005c67f6
            unsigned int w = g_0x007f97d0->m_7a28;
            if (w < 0x280 || w > 0x4000)
                g_0x007f97d0->m_7a28 = 0x2a;
        }
        fp("VideoMode", "Height", "*NULL*", configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fea54; 0x005fea44; 0x005fbec0; 0x005fb6d8
        if (configBuffer[0] != '*') {
            g_0x007f97d0->m_7a2c = atoi(configBuffer);  // 0x005c67f6
            if (g_0x007f97d0->m_7a2c < 0x1e0 || g_0x007f97d0->m_7a2c > 0x4000) {
                g_0x007f97d0->m_7a28 = 0x2a;
                g_0x007f97d0->m_7a2c = 0x2a;
            }
        }
        fp("VideoMode", "RefreshRate", "*NULL*", configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fea54; 0x005fea38; 0x005fbec0; 0x005fb6d8
        if (configBuffer[0] != '*') {
            g_0x007f97d0->m_7a30 = atoi(configBuffer);  // 0x005c67f6
            if (g_0x007f97d0->m_7a30 > 300)
                g_0x007f97d0->m_7a30 = 0;
        }
        fp("VideoMode", "BitsPerPixel", "*NULL*", configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fea54; 0x005fea28; 0x005fbec0; 0x005fb6d8
        if (configBuffer[0] == '*')
            goto LAB_544a;
        p = configBuffer;
        goto LAB_5434;
    } else {
        g_0x007f97d0->m_7a28 = 0x2a;
        g_0x007f97d0->m_7a2c = 0x2a;
        g_0x007f97d0->m_7a30 = 0;
        char legacyBuffer[32];
        switch (g_VideoMode) {   // 0x007cf264
        case 0: g_0x007f97d0->m_7a28 = 0x280; g_0x007f97d0->m_7a2c = 0x1e0; break;
        case 1: g_0x007f97d0->m_7a28 = 0x320; g_0x007f97d0->m_7a2c = 0x258; break;
        case 2: g_0x007f97d0->m_7a28 = 0x400; g_0x007f97d0->m_7a2c = 0x300; break;
        case 3: g_0x007f97d0->m_7a28 = 0x500; g_0x007f97d0->m_7a2c = 0x400; break;
        case 4: g_0x007f97d0->m_7a28 = 0x640; g_0x007f97d0->m_7a2c = 0x4b0; break;
        }
        fp = GetPrivateProfileStringA;
        fp(g_0x005fb6b4, strings_LoadScreenUp + 460, "*NULL*", legacyBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fbec0; 0x005fb6d8; 0x0060430c
        if (legacyBuffer[0] == '*') {
            g_0x00602608 = 0x10;
            WritePrivateProfileStringA(g_0x005fb6b4, strings_LoadScreenUp + 460, strings_LoadScreenUp + 456, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x0060430c; 0x00604308
            goto LAB_5454;
        }
        p = legacyBuffer;
        goto LAB_5434;
    }

LAB_544a:
    g_0x00602608 = 0x10;
    goto LAB_5454;

LAB_5434:
    g_0x00602608 = atoi(p);  // 0x005c67f6
    if (g_0x00602608 == 0x10) goto LAB_5454;
    if (g_0x00602608 == 0x20) goto LAB_5454;
    g_0x00602608 = 0x10;

LAB_5454:
    {
    char configBuffer[32];
    g_UseD3DTextureCompression &= 0;   // 0x0063d6c4
    fp(g_0x005fb6b4, strings_LoadScreenUp + 428, "*NULL*", configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fbec0; 0x005fb6d8; 0x006042ec
    {
        char c = configBuffer[0];
        if (c == '*') {
            g_UseD3DTextureCompression = 0;   // 0x0063d6c4
            WritePrivateProfileStringA(g_0x005fb6b4, strings_LoadScreenUp + 428, "FALSE", ".\\eqclient.ini");   // 0x005fb6b4; 0x00603da4; 0x005fb6d8; 0x006042ec
        } else if (c == 'T' || c == 't' || c == '1') {
            g_UseD3DTextureCompression = 1;   // 0x0063d6c4
        }
    }

    int deviceHandle = t3dInitializeDevice((int)(g_0x0063bee8 + g_0x0063beb8 * 0x14c), this->Hwnd, 1, (int)&g_0x00602608, g_UseD3DTextureCompression);   // 0x007f9a60; 0x0063d6c4; 0x0063bee8
    FDBG2(strings_LoadScreenUp + 396, deviceHandle);   // 0x006042cc
    t3dSetColorKey(0xff00ff);   // 0x007f9aec

    int worldHandle = t3dCreateWorld(this->Hwnd, 0);   // 0x007f98dc

    this->World = worldHandle;
    t3dDefineAI(worldHandle, strings_LoadScreenUp + 380, (void*)FlyCamCallBack);   // 0x007f9934; 0x0049c215; 0x006042bc
    t3dDefineAI(this->World, strings_LoadScreenUp + 364, (void*)SpriteCallBack);   // 0x007f9934; 0x0049c251; 0x006042ac
    t3dDefineAI(this->World, strings_LoadScreenUp + 348, (void*)AIStubCallback);   // 0x007f9934; 0x0049c23a; 0x0060429c
    t3dDefineAI(this->World, strings_LoadScreenUp + 332, (void*)SpriteCallBack2);   // 0x007f9934; 0x0049c2ed; 0x0060428c
    t3dDefineAI(this->World, strings_LoadScreenUp + 316, (void*)LadderCallBack);   // 0x007f9934; 0x0049c341; 0x0060427c
    t3dDefineAI(this->World, strings_LoadScreenUp + 300, (void*)TreeCallBack);   // 0x007f9934; 0x0049c388; 0x0060426c
    FDBG(strings_LoadScreenUp + 276);   // 0x00604254

    int z = 0;
    if (this->RenderContext == z) {
        this->RenderContext = t3dCreateRenderContext(0x2a);   // 0x007f98d4
        SetUserRender(z); // 0x004afb6e
    }

    g_pDisplay->SetGammaCorrection(0.25f * g_Gamma + 0.5f); // 0x00798acc; 0x004a94f5; 0x005e60ec, 0x005e620c
    t3dEnableAutoMipMapping(z, g_MipMapping);   // 0x007f997c; 0x00798b20
    FDBG(strings_LoadScreenUp + 244);   // 0x00604234
    RecreatePalette(this->BmpWad[0], (int)(strings_LoadScreenUp + 232));   // 0x004a3cb6; 0x00604228
    FDBG(strings_LoadScreenUp + 208);   // 0x00604210
    t3dSetRenderContextTransparentPen(this->RenderContext, 10);   // 0x007f9b94
    this->Camera = t3dCreateCamera();   // 0x007f98b8
    FDBG(strings_LoadScreenUp + 184);   // 0x006041f8

    if (g_bNewUI != cz) {
        g_mouse_screen_res_x = g_0x007f97d0->m_7a28;
        g_mouse_screen_res_y = g_0x007f97d0->m_7a2c;
        g_viewport_left = 0;
        g_viewport_top = 0;   // 0x0079854a
        g_viewport_right = *(short*)&g_0x007f97d0->m_7a28;
        g_viewport_bottom = *(short*)&g_0x007f97d0->m_7a2c;   // 0x0079854e
        g_pDisplay->UpdateCameraAfterModeSwitch(); // 0x004acb64
        const char *fmt = "%d";   // 0x005fb348
        sprintf(configBuffer, fmt, g_0x007f97d0->m_7a28);  // 0x005c5f6c
        WritePrivateProfileStringA("VideoMode", "Width", configBuffer, ".\\eqclient.ini");   // 0x005fea54; 0x005fea4c; 0x005fb6d8
        sprintf(configBuffer, fmt, g_0x007f97d0->m_7a2c);  // 0x005c5f6c
        WritePrivateProfileStringA("VideoMode", "Height", configBuffer, ".\\eqclient.ini");   // 0x005fea54; 0x005fea44; 0x005fb6d8
        sprintf(configBuffer, fmt, g_0x007f97d0->m_7a30);  // 0x005c5f6c
        WritePrivateProfileStringA("VideoMode", "RefreshRate", configBuffer, ".\\eqclient.ini");   // 0x005fea54; 0x005fea38; 0x005fb6d8
        sprintf(configBuffer, fmt, g_0x007f97d0->m_7a20);  // 0x005c5f6c
        WritePrivateProfileStringA("VideoMode", "BitsPerPixel", configBuffer, ".\\eqclient.ini");   // 0x005fea54; 0x005fea28; 0x005fb6d8
    } else {
        if (g_0x006028bc != 0) {
            FDBG(strings_LoadScreenUp + 152);   // 0x006041d8
            FDBG(strings_LoadScreenUp + 144);   // 0x006041d0
            int vm = g_VideoMode;   // 0x007cf264
            g_0x006028bc = 0;
            if (vm != 0 && g_pDisplay->SupportsVidMode(vm) == 0) { // 0x004acac4
                g_VideoMode = 0;   // 0x007cf264
                g_0x00798af0 = 1;
                g_pEverQuest->saveOptions(); // 0x0053698a
            }
        }
        FDBG(strings_LoadScreenUp + 116);   // 0x006041b4
        ChangeVideoMode(0); // 0x004acc0f
    }
    }

    this->DirectDrawInitialized = 1;
    FDBG(strings_LoadScreenUp + 92);   // 0x0060419c
    /* dllimport: c2 CSEs the load itself */
    g_FontArial10 = t3dCreateFont("Arial", 0xa, 0, 0);   // 0x007f9910; 0x0063d3a8; 0x00602244
    g_FontArial12 = t3dCreateFont("Arial", 0xc, 0, 0);   // 0x007f9910; 0x0063d3ac; 0x00602244
    g_FontArial14 = t3dCreateFont("Arial", 0xe, 0, 0);   // 0x007f9910; 0x0063d3b0; 0x00602244
    g_FontArial15 = t3dCreateFont("Arial", 0xf, 0, 0);   // 0x007f9910; 0x0063d3b4; 0x00602244
    g_FontArial16 = t3dCreateFont("Arial", 0x10, 0, 0);   // 0x007f9910; 0x0063d3b8; 0x00602244
    g_FontArial20 = t3dCreateFont("Arial", 0x14, 0, 0);   // 0x007f9910; 0x0063d3bc; 0x00602244

    if (g_bNewUI != cz)
        InitEverQuestLocale(g_LocaleIndex); // 0x004a13ba
    FDBG(strings_LoadScreenUp + 68);   // 0x00604184
    if (g_bNewUI != cz)
        InitNewUI(); // 0x004a5866
    FDBG(strings_LoadScreenUp + 44);   // 0x0060416c
    g_pEqSoundManager->SetMusicSelection(1, 1); // 0x004d54c1
    FDBG(strings_LoadScreenUp + 20);   // 0x00604154
    g_pEverQuest->DoLoadScreen(0); // 0x0054498e
    FDBG(strings_LoadScreenUp);   // 0x00604140
}
