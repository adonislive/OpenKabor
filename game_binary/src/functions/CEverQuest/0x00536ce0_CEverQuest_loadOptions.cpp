#include "EqSoundManager.h"
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include <stdio.h>  // sprintf, sscanf, fclose, fread, fopen, fseek, _unlink (the real C runtime header)
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00798ad4; // best guess: g_shadowsEnabled
extern int g_0x00798ad8; // best guess: g_textureQuality
extern int g_0x00798adc; // best guess: g_useMipMapping
extern int g_0x00798ae0; // best guess: DrawTheSky_SkyLayers
extern int g_0x00798ae4; // best guess: g_particleDetailLevel
extern int g_0x00798ae8; // best guess: LevelofDetail
extern int g_0x00798aec; // best guess: g_distortionEffectsEnabled
extern int g_0x00798af0; // best guess: g_targetWindowStyle
extern int g_0x00798af8; // best guess: ShowNPCNamesGUIButtonBoolean
extern int g_0x00798b08; // best guess: g_uiAnimationSpeed
extern int g_0x00798b0c; // best guess: cam_mod_current_sensitivity
extern int g_0x00798b10; // best guess: g_useTrilinearFiltering
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern int g_0x00798b20; // best guess: EverQuest_ptr_plus_376
extern int g_0x00798c30;
extern int g_0x00798c4c;
extern int g_0x00799684;
extern int g_0x007cf264; // best guess: g_videoMode
// 0x00536ce0 CEverQuest::loadOptions

extern "C" {
#pragma bss_seg(".datz$00798acc")
extern "C" { float g_0x00798acc; }   // 0x00798acc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798afc")
extern "C" { int g_0x00798afc; }   // 0x00798afc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798b00")
extern "C" { int g_0x00798b00; }   // 0x00798b00 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798b04")
extern "C" { int g_0x00798b04; }   // 0x00798b04 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798b28")
extern "C" { int g_0x00798b28; }   // 0x00798b28 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798bf4")
extern "C" { int g_0x00798bf4; }   // 0x00798bf4 zero-fill: placed by its section name
#pragma bss_seg()
    // each "extern" line below that names a data file is defined there
    extern "C" char g_0x007985e8;   // g_mouse_y_invert (CEverQuest_data.cpp; C linkage, the char it is)
    extern float g_0x007f6f6c;   // CEverQuest_data.cpp
    extern float g_0x007f6f70;   // CEverQuest_data.cpp
    extern float g_0x007f6f74;   // CEverQuest_data.cpp
    extern int g_0x00799660;   // CDisplay_data.cpp
    extern int g_0x007d0260;   // CActionsWnd_data.cpp

    // g_0x005e6200: read as 0.01f (data placement: the literal sits at 0x005e6200)

    __declspec(selectany) char g_0x005fb6b4[12] = {0x44,0x65,0x66,0x61,0x75,0x6c,0x74,0x73,0x0,0x0,0x0,0x0};    // "Defaults"


void __cdecl setLOD(int);  // 0x004fff53; setLOD
}
void default_key_bindings();  // 0x0055a83b (C++ linkage, as Mac's; outside the extern "C" block)
unsigned int __cdecl readKeyMapFromIni(int keyIndex, int alternate);   // definer's C++ declaration; 0x00525520

typedef void (__cdecl *FseekFn)(void*, int, int);
typedef void (__cdecl *FreadFn)(void*, int, int, void*);
typedef void (__cdecl *FcloseFn)(void*);

extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);




static void zoomClampRef(float hi, float* v)
{
    if (*v < 1.0f)   // 0x005e780c
        *v = 1.0f;
    else if (*v > hi)
        *v = hi;
}

#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_PCNames
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00798c38[];   // 0x00798c38, its own symbol
extern "C" char g_0x007cdc4c[];   // 0x007cdc4c (the block; uses below at offsets into it)
extern "C" char strings_EqOptions1[];   // 0x00612978 (the block; uses below at offsets into it)
extern int g_0x007996f8;   // 0x007996f8
extern int g_0x00798c1c;   // 0x00798c1c
extern "C" char strings_SpellParticleNearClipPlane[];   // 0x006128fc
extern "C" char g_0x007996dc[];   // 0x007996dc
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
void CEverQuest::loadOptions()   // 0x00536ce0
{
    char iniBuffer[256];
    char defaultValue[256];
    char filePath[128];
    char settingBuffer[32];
    char valueBuffer[16];
    int volumeValue;
    int mipMappingEnabled;
    float floatValue;
    void* fp;
    int fileHandle;

    default_key_bindings();   // 0x0055a83b

    unsigned int* keyMapPtr = (unsigned int*)(g_0x007cdc4c + 4);   // 0x007cdc50
    int keyIndex = 1;
    fileHandle = 0x7e;
    do {
        unsigned int primaryKey = readKeyMapFromIni(keyIndex, 0);   // 0x00525520
        if (primaryKey != 0xfffffffe)
            keyMapPtr[-0x100] = primaryKey;
        unsigned int alternateKey = readKeyMapFromIni(keyIndex, 1);   // 0x00525520
        if (alternateKey != 0xfffffffe)
            *keyMapPtr = alternateKey;
        keyIndex++;
        keyMapPtr++;
        fileHandle--;
    } while (fileHandle != 0);

    strcpy(filePath, strings_EqOptions1 + 156);  // 0x005c63c0; 0x00612a14
    _unlink(filePath);  // 0x005ca2a7
    strcpy(defaultValue, strings_EqOptions1 + 152);  // 0x005c63c0; 0x00612a10
    GetPrivateProfileStringA(g_0x005fb6b4,strings_EqOptions1 + 144, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x00612a08
    sscanf(iniBuffer, "%f", &floatValue);  // 0x005c6729; 0x0060c930
    g_Gamma = floatValue;   // 0x00798acc

    strcpy(defaultValue, strings_EqOptions1 + 140);  // 0x005c63c0; 0x00612a04
    GetPrivateProfileStringA(g_0x005fb6b4,strings_EqOptions1 + 128, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x006129f8
    sscanf(iniBuffer, "%d", &volumeValue);  // 0x005c6729; 0x005fb348
    g_SoundVolume = volumeValue;   // 0x00798b00

    strcpy(defaultValue, strings_EqOptions1 + 140);  // 0x005c63c0; 0x00612a04
    GetPrivateProfileStringA(g_0x005fb6b4,strings_EqOptions1 + 116, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x006129ec
    sscanf(iniBuffer, "%d", &volumeValue);  // 0x005c6729; 0x005fb348
    g_MusicVolume = volumeValue;   // 0x00798afc

    strcpy(defaultValue, strings_EqOptions1 + 112);  // 0x005c63c0; 0x006129e8
    GetPrivateProfileStringA(g_0x005fb6b4,strings_SpellParticleNearClipPlane + 52, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x00612930
    sscanf(iniBuffer, "%f", &floatValue);  // 0x005c6729; 0x0060c930
    if (floatValue < 0.0f) {   // 0x005e6f4c
        floatValue = 0.0f;
    } else if (floatValue > 1.0f) {   // 0x005e780c
        floatValue = 1.0f;
    }
    g_SpellParticleDensity = floatValue;   // 0x007f6f6c

    strcpy(defaultValue, strings_EqOptions1 + 112);  // 0x005c63c0; 0x006129e8
    GetPrivateProfileStringA(g_0x005fb6b4,strings_SpellParticleNearClipPlane + 28, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fb6d8; 0x00612918
    sscanf(iniBuffer, "%f", &floatValue);  // 0x005c6729; 0x0060c930
    if (floatValue < 0.0f) {   // 0x005e6f4c
        floatValue = 0.0f;
    } else if (floatValue > 1.0f) {   // 0x005e780c
        floatValue = 1.0f;
    }
    g_SpellParticleOpacity = floatValue;   // 0x007f6f70

    strcpy(defaultValue, strings_EqOptions1 + 108);  // 0x005c63c0; 0x006129e4
    GetPrivateProfileStringA(g_0x005fb6b4,strings_SpellParticleNearClipPlane, defaultValue, iniBuffer, 0xff, ".\\eqclient.ini");   // 0x005fb6b4; 0x006128fc; 0x005fb6d8
    sscanf(iniBuffer, "%f", &floatValue);  // 0x005c6729; 0x0060c930
    if (floatValue < 1.0f) {   // 0x005e780c
        floatValue = 1.0f;
    }
    else if (floatValue > 8.0f) {
        floatValue = 8.0f;
    }
    g_SpellParticleNearClipPlane = floatValue;   // 0x007f6f74

    strcpy(filePath, strings_EqOptions1 + 92);  // 0x005c63c0; 0x006129d4
    fp = fopen(filePath, "rb");  // 0x005c7486; 0x005fd168
    if (fp == 0) {
        g_pDisplay->default_cameras(); // 0x004a3b4b
        memcpy((void*)&g_0x00798c1c, (void*)g_0x007996dc, 0x1c);  // 0x005c6c50; 0x00798c1c; 0x007996dc
        memcpy((void*)g_0x00798c38, (void*)&g_0x007996f8, 0x1c);  // 0x005c6c50; 0x007996f8; 0x00798c38
        g_0x00798aec = -1;
        g_0x00798b08 = 0;
        g_AnonymousState = 0;   // 0x00798ad0
        g_0x00798ad4 = 0;
        g_InvertYAxis = 0;   // 0x00798b10
        g_LookSpring = 0;   // 0x00798b14
        g_FastItemDestroy = 0;   // 0x00798b1c
        g_MipMapping = 0;   // 0x00798b20
        kDisableBadWordFilter = 0;
        g_ClipPlane = 0;   // 0x00798b28
        g_PCNames = 1;
        g_0x00798af8 = 1;
        g_0x00798af0 = 1;
        g_LevelOfDetail = 1;   // 0x00798ae8
        g_GuildInvites = 1;   // 0x00798adc
        g_PlayerTrade = 2;   // 0x00798ad8
        g_Sky = 1;   // 0x00798ae0
        g_ParticleDensity = 3;   // 0x00798ae4
        g_MouseSensitivity = 4;   // 0x00798b0c
        g_MouseLook = 1;   // 0x00798b18
        unsigned int* optionPtr = (unsigned int*)0x798bf4;   // g_ChatFilters[0] .. [5] (the channel filters) by address, left on purpose (measured): from &g_ChatFilters c2 schedules the loop's rep stosd after the next store (as in CEverQuest::CEverQuest)
        for (int i = 6; i != 0; i--)
            *optionPtr++ = 1;
        g_filter_other_miss = 0;
        g_filter_my_misses = 1;
        g_filter_other_hit = 1;
        g_filter_atk_miss_me = 1;
        for (int j = 0; j < 20; j++) {
            g_OptionsFriendsList[j][0] = 0;
            g_OptionsIgnoreList[j][0] = 0;
        }
        saveOptions();
    } else {
        ((FseekFn)fseek)(fp, 0, 0);  // 0x005c7b34; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((FreadFn)fread)((void*)&g_0x00798acc, 0xb88, 1, fp);  // 0x005c733e; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00798acc
        ((FcloseFn)fclose)(fp);  // 0x005c72c1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }

    g_pEqSoundManager->SetMusicVolume((float)((g_MusicVolume * 100) / 20) * (0.01f)); // 0x00798afc; 0x004d60cc
    g_pEqSoundManager->SetWaveVolume((float)((g_SoundVolume * 100) / 20) * (0.01f)); // 0x00798b00; 0x004d60a9
    g_pEqSoundManager->SetEffectsLevel((float)((g_SoundRealism * 100) / 20) * (0.01f)); // 0x00798b04; 0x004d6071
    g_pEqSoundManager->SetMixAhead(g_SoundMixAhead); // 0x004d6094

    if (g_0x00798aec != -0x2a) {
        int vm = g_0x00798aec;
        g_VideoMode = vm;   // 0x007cf264
        g_0x00798aec = -0x2a;
        sprintf(valueBuffer, "%d", vm);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA(g_0x005fb6b4,"VideoMode", valueBuffer, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fea54; 0x005fb6d8
        saveOptions();
    }

    if (g_Gamma <= 0.0f || g_Gamma > 8.0f)   // 0x00798acc; 0x005e6f4c
        g_Gamma = 4.0f;   // 0x00798acc

    int clampVal = g_Sky;   // 0x00798ae0
    if (clampVal < 0 || 2 < clampVal)
        g_Sky = 1;   // 0x00798ae0
    clampVal = g_ParticleDensity;   // 0x00798ae4
    if (clampVal < 0 || 3 < clampVal)
        g_ParticleDensity = 3;   // 0x00798ae4
    clampVal = g_MouseSensitivity;   // 0x00798b0c
    if (clampVal < 1 || 8 < clampVal)
        g_MouseSensitivity = 4;   // 0x00798b0c

    // Left by address on purpose: the store below is g_mouse_sensitivity (0x0079858a); its line holds a form the project's
    // guardrail does not let us rewrite, so it keeps its address spelling.
    *(short*)((int*)((unsigned char*)&g_0x00798588 + 0x2)) = *(volatile short*)&g_MouseSensitivity;   // 0x00798b0c; 0x0079858a
    g_mouse_y_invert = *(char*)&g_InvertYAxis;   // 0x007985e8; 0x00798b10
    g_MouseLookEnabled = *(char*)&g_MouseLook;   // 0x00798b18; 0x00798571
    setLOD(g_LevelOfDetail);   // 0x004fff53; 0x00798ae8
    g_pDisplay->SetPCloudDensity(g_ParticleDensity); // 0x00798ae4; 0x004a9507

    if (g_PCNames == 0)
        g_pDisplay->TurnCharacterNameSpritesOff(); // 0x004b1471
    if (g_0x00798af8 == 0)
        g_pDisplay->TurnNPCNameSpritesOn(); // 0x004b14da

    if (*(float*)&g_0x00798c30 <= 0.0f || *(float*)&g_0x00798c30 >= 500.0f ||   // 0x005e6f4c, 0x005e7370
        *(float*)&g_0x00798c4c <= 0.0f || *(float*)&g_0x00798c4c >= 500.0f) {   // 0x005e6f4c, 0x005e7370
        g_pDisplay->default_cameras(); // 0x004a3b4b
        memcpy((void*)&g_0x00798c1c, (void*)g_0x007996dc, 0x1c);  // 0x005c6c50; 0x00798c1c; 0x007996dc
        memcpy((void*)g_0x00798c38, (void*)&g_0x007996f8, 0x1c);  // 0x005c6c50; 0x007996f8; 0x00798c38
        saveOptions();
    } else {
        memcpy((void*)g_0x007996dc, (void*)&g_0x00798c1c, 0x1c);  // 0x005c6c50; 0x007996dc; 0x00798c1c
        memcpy((void*)&g_0x007996f8, (void*)g_0x00798c38, 0x1c);  // 0x005c6c50; 0x007996f8; 0x00798c38
    }

    strcpy(filePath, strings_EqOptions1 + 76);  // 0x005c63c0; 0x006129c4
    fp = fopen(filePath, "rb");  // 0x005c7486; 0x005fd168
    if (fp == 0) {
        g_filter_pcspells = 0;
        g_filter_npcspells = 0;
        g_filter_bardsongs = 0;
        *(float*)&g_0x00799660 = 1.0f;
        g_Voice = 0;
        g_VRDelay = 0;
        g_FastDrop = 0;
        g_filter_dmgshields = 0;
        g_LootNoDrop = 0;
        g_ReverseSound = 0;
        g_filter_criticalspells = 0;
        g_filter_criticalmelee = 0;
        g_0x00799684 = 0;
        saveOptions2();
    } else {
        ((FseekFn)fseek)(fp, 0, 0);  // 0x005c7b34; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((FreadFn)fread)(&g_filter_pcspells, 0x34, 1, fp);  // 0x005c733e; the eqOptions2.opt block: the 13 option ints from g_filter_pcspells (0x00799654) on (saveOptions2); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((FcloseFn)fclose)(fp);  // 0x005c72c1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }

    if (*(float*)&g_0x00799660 == 0.0f) {   // 0x005e6f4c
        g_ClipPlane = 5;   // 0x00798b28
        *(float*)&g_0x00799660 = 1.0f;
    }

    mipMappingEnabled = 0;
    GetPrivateProfileStringA(g_0x005fb6b4,strings_EqOptions1 + 64, "*NULL*", settingBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6b4; 0x005fbec0; 0x005fb6d8; 0x006129b8
    if (settingBuffer[0] == '*') {
        WritePrivateProfileStringA(g_0x005fb6b4,strings_EqOptions1 + 64, "FALSE", ".\\eqclient.ini");   // 0x005fb6b4; 0x00603da4; 0x005fb6d8; 0x006129b8
    } else if (settingBuffer[0] == 'T' || settingBuffer[0] == 't' || settingBuffer[0] == '1') {
        mipMappingEnabled = 1;
    }
    g_MipMapping = mipMappingEnabled;   // 0x00798b20

    if (2 < g_filter_pcspells)
        g_filter_pcspells = 2;
}
#pragma optimize("y", on)
