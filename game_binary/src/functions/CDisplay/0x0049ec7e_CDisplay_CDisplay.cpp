extern "C" unsigned char g_0x007cd844[];   // container of the data around 0x007cd844
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
// 0x0049ec7e CDisplay_CDisplay
// The class's constructor (MMOBUGS's list EQClasses.cpp:3335, Mac __ZN8CDisplayC1EP6HWND__); the label had another
// function's name, CEverQuest::loadOptions 0x00536ce0.
// if(i<=0x23) with embedded labels matching Ghidra decomp + structured 2nd/3rd

#include <string.h>  // memset (the real C runtime header)
#include "CDisplay.h"
#include "EQMisc.h"   // g_LocaleIndex
#include "EQGfx_Dx8.h"   // t3dInitializeLibrary, t3dSetCensorship, t3dInitReferenceList
extern "C" char strings_DisplayInitPointA[];   // 0x00603ba4
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(int, int); // 0x005e3168 LocalAlloc
extern int g_0x0063b8ec; // best guess: bSelectedCamera
extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_
extern "C" int g_0x00799770;  // best guess: languageId
extern int g_0x007cd848; // best guess: g_optionsInitialized
extern "C" int g_0x0063b7c8;
extern "C" float g_0x00798ac8;

extern "C" void __cdecl InitUserDefinedColors();   // 0x004aa43d; kept free (see the note in its file)
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

// 0x0049ec7e
CDisplay::CDisplay(HWND__* hwnd)
{
    int zero = 0;

    BaseAmbientLight = 0.18f;   // 0x3e3851ec
    AmbientLightDefinition = zero;
    Indoors = (char)zero;
    GameTimeMs = zero;
    SkyStep = (unsigned char)zero;
    SkyType = zero;
    InitUserDefinedColors();   // 0x004aa43d

    int i = 0;
    do {
        // FIRST
        if (i <= 0x23) {
            if ((i < 0x22 && i != zero) &&
                (i <= 0x10 || (i > 0x12 && (i <= 0x14 || i > 0x20))))
                goto LAB_ecd0;
        LAB_ed09:
            AnimationIsKeyEvent[i] = 1;
        } else {
            if (i >= 0x25 && (i <= 0x26 || (i > 0x2f && i <= 0x4e)))
                goto LAB_ed09;
        LAB_ecd0:
            AnimationIsKeyEvent[i] = (char)zero;
        }

        // SECOND
        if (i >= 2 && (i <= 9 || (i > 0x26 && i <= 0x2c))) {
            AnimationIsAttack[i] = 1;
        } else {
            AnimationIsAttack[i] = (char)zero;
        }

        // THIRD
        if (i >= 0x11 && (i <= 0x12 || i == 0x20 ||
                          (i > 0x49 && (i <= 0x4c || i == 0x4e)))) {
            AnimationIsMovement[i] = 1;
        } else {
            AnimationIsMovement[i] = (char)zero;
        }
        i++;
    } while (i < 0x4f);

    int langId = g_LocaleIndex;
    g_0x0063b8ec = (langId == 1) ? 2 : 0;
    SwitchToDefaultCameraMode();
    InitAnimationPrefixes(); // 0x004d7a21
    AnimatePlayers = 1;
    *(char*)&g_0x007cd848 = 1;
    NearbyActorsTime = zero;
    NearbyActorCount = zero;
    Unknown0138 = zero;
    BmpWad[0] = zero;
    BmpWad[1] = zero;
    BmpWad[2] = zero;
    BmpWad[3] = zero;
    BmpWad[4] = zero;
    BmpWad[5] = zero;
    BmpWad[6] = zero;
    BmpWad[7] = zero;
    BmpWadUi = zero;
    SpecialEnvironment = (char)zero;
    *(char*)&g_0x0063b7c8 = (char)zero;
    WorldDisplayStarted = zero;
    DirectDrawInitialized = zero;
    ParticleSystemOn = zero;
    WorldLoaded = (char)zero;
    CursorHasItem = (char)zero;
    CursorMoneyType = (char)zero;
    CursorHasHotButton = (char)zero;
    CollisionSphere = zero;
    Hwnd = (int)hwnd;
    LastResult = zero;
    fdebug(strings_DisplayInitPointA + 24);   // 0x00564b10; 0x00603bbc
    t3dInitializeLibrary();   // 0x007f9a68
    t3dSetCensorship(zero);   // 0x007f9a64
    fdebug(strings_DisplayInitPointA);   // 0x00564b10; 0x00603ba4
    FieldOfView = 110.0f;   // 0x42dc0000
    Unknown2894 = 1.25f;   // 0x3fa00000
    YonClip = 600.0f;   // 0x44160000
    HitherClip = 1.0f;
    Unknown2898 = zero;
    g_0x0063be88 = zero;
    Palette = zero;
    RenderContext = zero;
    World = zero;
    Camera = zero;
    MyLightDefinition = zero;
    Unknown2850 = zero;
    memset(Unknown013C, zero, 10000);  // 0x005c6810
    Unknown284C = (short)zero;
    TorchLight = zero;
    MagicTorchLight = zero;
    SmallLanternLight = zero;
    LargeLanternLight = zero;
    SmallMagicLight = zero;
    LargeMagicLight = zero;
    CandleLight = zero;
    SunLightDefinition = zero;
    SunLight = zero;
    SunDirectionalLight = zero;
    BloodCloud = zero;
    NameFont = zero;
    Unknown287C = 0x40800000;
    Unknown2CE2 |= (char)0xff;
    Unknown2CE0 |= (char)0xff;
    Unknown2880 = 0x40000000;
    Unknown2884 = 0x40400000;
    Unknown2CE1 = (char)zero;
    Unknown2CE3 = (char)zero;

    void* mem = LocalAlloc(0x40, 0x10); // 0x005e3168
    void (__cdecl* pMemInit)(void*, int) = t3dInitReferenceList;   // 0x007f9a6c
    ZoneList = (ReferenceList*)mem;
    pMemInit(mem, 0x14);
    pMemInit(&NearbyActors, 0x32);
    pMemInit(&VisibleReferenceList, 0x32);
    default_cameras();   // 0x004a3b4b
    SkyMode = 1;
    FogAvailable = 1;
    g_0x00798ac8 = 0.0f;
    g_AutoSaveTicks = (char)zero;   // 0x007cd847
    g_RunMode = (char)zero;   // 0x0079856d
    (*(char*)((unsigned char*)&g_0x0079856c + 0x3)) = (char)zero;   // 0x0079856f, left by address on purpose: this constructor only clears it and nothing in our code reads it, so it has no name
    InfravisionBlue = 0x64;
    InfravisionGreen = (char)zero;
    InfravisionRed = (char)zero;
}
