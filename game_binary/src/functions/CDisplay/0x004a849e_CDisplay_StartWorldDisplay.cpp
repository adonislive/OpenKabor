#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x007ce458[];   // container of the data around 0x007ce458
extern "C" unsigned char g_0x007cd844[];   // container of the data around 0x007cd844
extern "C" unsigned char g_0x007ce44c[];   // container of the data around 0x007ce44c
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat, strcmp, _stricmp (the real C runtime header)
extern const float g_0x005e8540;   // 0x005e8540 .rdata -0.707f (const; defined in CDisplay_data.cpp)
extern void* g_0x006028c0; // PTR_DAT pushed to createLightDef -- a pointer to g_0x0063be6c (was extern int)
extern int g_0x0063b924; // best guess: EQ_POINTER_WORLD_SPACE_TO_SCREEN_SPACE_CAMERA_DATA
extern int g_0x0063b928; // best guess: CameraInfo
extern float g_0x0063be6c;
extern float g_0x0063be70;
extern float g_0x0063be74;
extern float g_0x0063be78;
extern float g_0x0063be7c;
extern float g_0x0063be80;
extern int g_0x00798af8; // ShowNPCNames
extern "C" int g_0x00799770; // languageId; C, decided for this address
extern int g_0x007b9644; // best guess: CastingRelated_Particle__
extern int g_0x007b9648; // ZoneID
extern int g_0x007f6f68; // best guess: null_00000000h_007f6f68
// The six t3d callbacks passed below, by symbol (were raw numbers: no relocation, so the link saw no reference)
extern "C" int __cdecl FlyCamCallBack(int*, int, int);   // 0x0049c215 (EQBBoard/)
extern "C" int __cdecl SpriteCallBack(int*, int, int);   // 0x0049c251 SpriteCallBack
extern "C" int __cdecl AIStubCallback(int*, int, int);   // 0x0049c23a
extern "C" int __cdecl SpriteCallBack2(int*, int, int);   // 0x0049c2ed
extern "C" int __cdecl LadderCallBack(int*, int, int);   // 0x0049c341
extern "C" int __cdecl TreeCallBack(int*, int, int);   // 0x0049c388
// 0x004a849e CDisplay_StartWorldDisplay
// thiscall, this=ESI, RET 8 (zoneId, unsigned char p2 unused), EBX=zero cache

// ---- cdecl callees (CALL rel32) ----
#include "CDisplay.h"
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" void  ProcessTPIndex(void*);                               // ProcessTPIndex 0x004f1e5b (EQMisc; msg_teleport_index is 0x00524560)
void __cdecl InitHitsModeArrays();   // definer's C++ declaration; 0x00500dbf
int __cdecl CreatePartEffects();   // definer's C++ declaration; 0x004d7397
#include "EQMisc.h"   // EqGetTime 0x004f35e0

// ---- function-pointer globals (CALL dword ptr [abs]) ----

// ---- data globals ----

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int  g_0x0063b920;

// language-indexed path table base 0x00622f48

// ---- float globals ----
extern "C" float g_0x00798acc;  // lighting intensity
extern "C" float g_0x005e8530;
extern "C" float g_0x0079857c;
extern "C" float g_0x00798578;

typedef int  (__cdecl *Fn_i_i)(int);
typedef int  (__cdecl *Fn_i_iccc)(int, const char*, void*);
typedef int  (__cdecl *Fn_clight)(int, const char*, int, void*, int, int, int);


#include "StringTable.h"

char __stdcall GetWorldFilePath(char* fileData, const char* filePath);   // the definer's declaration (?GetWorldFilePath@@YGDPADPBD@Z, 0x004a7d09)



#include "EQWorldData.h"
#include "EQGfx_Dx8.h"   // t3dCreateRenderContext, t3dSetRenderContextMMXEnabled, t3dSetRenderContextTransparentPen, ...
extern "C" char g_0x00807aa8[];   // 0x00807aa8, its own symbol
extern char g_0x008079ac;   // 0x008079ac (the block; uses below at offsets into it)
extern "C" char strings_LoadWorldEnd[];   // 0x00604534 (the block; uses below at offsets into it)
extern "C" char strings_LoadScreenUp[];   // 0x00604140 (the block; uses below at offsets into it)
extern "C" char strings_Chr2[];   // 0x00604a90
extern "C" char strings_StartWorld7ExecutedSomeMoreCodeAndStopRe[];   // 0x006048ac
extern "C" char strings_StartWorldDone[];   // 0x006047bc
// 0x004a849e
void CDisplay::StartWorldDisplay(int zoneId, unsigned char p2)
{
    int zero = 0;
    char messageBuffer[512];      // [EBP-0x890]  fffff770
    char errorBuffer[512];        // [EBP-0x690]  fffff970
    char secondaryFilePath[512];  // [EBP-0x490]  fffffb70
    char zoneFilePath[512];       // [EBP-0x290]  fffffd70
    char lightName[20];           // [EBP-0x90]   ffffff70
    char fileNameBuffer[64];      // [EBP-0x7c]
    float lightColor[3];          // [EBP-0x3c]
    float lightDir[3];            // [EBP-0x30]
    float lightDefParam;          // [EBP-0x24]
    char zoneName[32];            // [EBP-0x20]

    LastResult = zero;
    g_ZoneRequestStatus = zero;
    g_AutoSaveTicks = (char)zero;   // 0x007cd847
    g_SafelockPassword[0] = (char)zero;
    g_VehicleFound = (char)zero;   // 0x007ce44c
    g_OnVehicle = (char)zero;   // 0x007ce44d
    g_DuckedUnderCeiling = (char)zero;   // 0x00798572
    g_DuckedUnderCeilingTime = zero;   // 0x00798574
    StartWorldDisplayZoneIndex = zoneId;   // 0x007b9648
    g_pEQWorldData->GetZoneNameFromIndex(zoneId, zoneName); // 0x00523f73
    g_0x007f6f68 = zero;
    InitHitsModeArrays();   // 0x00500dbf
    AmbientLightDefinition = zero;

    if (_stricmp(zoneName, "arena2") != 0 &&  // 0x005ca3d0; 0x00604718
        _stricmp(zoneName, "erudsxing2") != 0) {  // 0x005ca3d0; 0x0060470c
        strcpy(errorBuffer, zoneName);  // 0x005c63c0
        strcat(errorBuffer, ".s3d");  // 0x005c63d0; 0x006046d4
        int msgId = STR_EVERQUEST_CANNOT_FIND_THE_ZONE_FILE;
        // Left on purpose (measured): 0x004a7d09 (MMOBUGS's CDisplay::GetWorldFilePath) is a CDisplay member in eqgame -- its callers pass this in ECX -- but declared as one in CDisplay.h it changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4 (still 0xD11 bytes, other registers), so it stays a free stdcall function of that name and this file calls it through the union below, with this in ECX.
        union { char (__stdcall* f)(char*, const char*); char (CDisplay::*m)(void*, void*); } u;   // 0x004a7d09: the definer's stdcall free function, called with this in ECX as before
        u.f = &::GetWorldFilePath;   // 0x004a7d09
        if (!(this->*u.m)(secondaryFilePath, errorBuffer)) {
            fdebug(strings_Chr2 + 468, secondaryFilePath, zoneId, zoneName);   // 0x00564b10; 0x00604c64
            build_token_string_PARAM((char*)(messageBuffer), msgId, zoneName, 0, 0, 0, 0, 0, 0, 0, 0);
            StartWorldDisplay_Bailout(messageBuffer);
        }
        if (!DoesFileExist((const char*)(secondaryFilePath))) {
            fdebug(strings_Chr2 + 380, secondaryFilePath, zoneId, zoneName);   // 0x00564b10; 0x00604c0c
            build_token_string_PARAM((char*)(messageBuffer), msgId, zoneName, 0, 0, 0, 0, 0, 0, 0, 0);
            StartWorldDisplay_Bailout(messageBuffer);
        }
    }

    g_pDisplay->SetGenericEnvironment();
    (*(short*)((unsigned char*)&g_0x007ce458 + 0x2)) = -1;   // 0x007ce45a, left by address on purpose: written only (CastSpell stores the casting spell's SpellType, StopSpellCast and StartWorldDisplay reset it); nothing in our code reads it, so it has no name
    g_0x007b9644 = zero;
    fdebug(strings_Chr2 + 340);   // 0x00564b10; 0x00604be4
    if (passed_solo != 0 || passed_tutorial != 0) {
        if (g_pSelf != 0)
            g_pSelf->ZoneId = zoneId;
        if (g_pCharInfo != 0)
            g_pCharInfo->ZoneId = zoneId;
        ProcessTPIndex(zoneName);   // 0x004f1e5b
    }

    SkyMode = 1;
    FogAvailable = 1;
    WeatherActive = (char)zero;
    FogStartStep = 0.0f;
    WeatherCloudsOn = (char)zero;
    WeatherChanging = (char)zero;
    FogEndStep = 0.0f;
    WeatherFade = (short)zero;
    LightningFlash = (char)zero;
    WeatherType = (char)zero;
    RainActive = zero;
    SnowActive = zero;

    if (RenderContext == 0) {
        RenderContext = t3dCreateRenderContext(0x2a);   // 0x007f98d4
        if (RenderContext == 0) {
            fdebug(strings_Chr2 + 292, secondaryFilePath);   // 0x00564b10; 0x00604bb4
            char* em = g_pStringTable->getString(STR_EVERQUEST_HAS_ENCOUNTERED_A_RENDERER_STARTUP, 0); // 0x007f9490; 0x00550efe
            sprintf(messageBuffer, em);  // 0x005c5f6c
            StartWorldDisplay_Bailout(messageBuffer);
        }
        SetUserRender(0);
    }

    fdebug(strings_Chr2 + 248);   // 0x00564b10; 0x00604b88
    g_pDisplay->SetGammaCorrection(0.25f * g_Gamma + 0.5f);   // 0x00798acc; 0x005e60ec, 0x005e620c
    t3dSetRenderContextMMXEnabled(RenderContext, 1);   // 0x007f9b8c
    RecreatePalette(BmpWad[0], (int)(strings_LoadScreenUp + 232));   // 0x004a3cb6; 0x00604228
    t3dSetRenderContextTransparentPen(RenderContext, 0xa);   // 0x007f9b94
    t3dSetRenderContextRGBModel(RenderContext, 1, Palette);   // 0x007f9b90
    t3dSetWorldKeepTexturePalettes(World, 1);   // 0x007f9bac
    Fn_i_iccc regCb = _imp__t3dDefineAI;  // 0x007f9934
    regCb(World, strings_LoadScreenUp + 380, (void*)FlyCamCallBack);   // 0x0049c215; 0x006042bc
    regCb(World, strings_LoadScreenUp + 364, (void*)SpriteCallBack);   // 0x0049c251; 0x006042ac
    regCb(World, strings_LoadScreenUp + 348, (void*)AIStubCallback);   // 0x0049c23a; 0x0060429c
    regCb(World, strings_LoadScreenUp + 332, (void*)SpriteCallBack2);   // 0x0049c2ed; 0x0060428c
    regCb(World, strings_LoadScreenUp + 316, (void*)LadderCallBack);   // 0x0049c341; 0x0060427c
    regCb(World, strings_LoadScreenUp + 300, (void*)TreeCallBack);   // 0x0049c388; 0x0060426c

    fdebug(strings_Chr2 + 212);   // 0x00564b10; 0x00604b64
    sprintf(zoneFilePath, strings_Chr2 + 196, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604b54
    if (DoesFileExist((const char*)(zoneFilePath))) {
        sprintf(zoneFilePath, strings_Chr2 + 184, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604b48
    } else {
        sprintf(zoneFilePath, strings_Chr2 + 176, zoneName);  // 0x005c5f6c; 0x00604b40
    }
    strcpy(fileNameBuffer, zoneFilePath);  // 0x005c63c0
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);

    sprintf(zoneFilePath, strings_Chr2 + 128, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604b10
    if (DoesFileExist((const char*)(zoneFilePath))) {
        sprintf(zoneFilePath, strings_Chr2 + 116, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604b04
    } else {
        sprintf(zoneFilePath, strings_Chr2 + 108, zoneName);  // 0x005c5f6c; 0x00604afc
    }
    strcpy(fileNameBuffer, zoneFilePath);  // 0x005c63c0
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    if (!LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0)) {
        LastResult = 1;
        fdebug(strings_Chr2 + 56, zoneFilePath);   // 0x00564b10; 0x00604ac8
        build_token_string_PARAM((char*)(errorBuffer), (int)(STR_EVERQUEST_CANNOT_LOAD_THE_ZONE_FILE), (char*)(zoneFilePath), 0, 0, 0, 0, 0, 0, 0, 0);
        StartWorldDisplay_Bailout(errorBuffer);
    }

    sprintf(zoneFilePath, strings_Chr2 + 36, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604ab4
    if (DoesFileExist((const char*)(zoneFilePath))) {
        sprintf(zoneFilePath, strings_Chr2 + 20, zoneName, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x00604aa4
    } else {
        sprintf(zoneFilePath, strings_Chr2 + 8, zoneName);  // 0x005c5f6c; 0x00604a98
    }
    strcpy(fileNameBuffer, zoneFilePath);  // 0x005c63c0
    strcpy(secondaryFilePath, zoneFilePath);  // 0x005c63c0
    strcat(secondaryFilePath, ".s3d");  // 0x005c63d0; 0x006046d4
    if (DoesFileExist((const char*)(secondaryFilePath))) {
        fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
        LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);
    }

    sprintf(zoneFilePath, strings_Chr2, zoneName);  // 0x005c5f6c; 0x00604a90
    sprintf(fileNameBuffer, strings_Chr2, zoneName);  // 0x005c5f6c; 0x00604a90
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);

    if (_stricmp(zoneName, "oasis") != 0 &&  // 0x005ca3d0; 0x00604a88
        _stricmp(zoneName, "butcher") != 0 &&  // 0x005ca3d0; 0x00604a80
        _stricmp(zoneName, "timorous") != 0 &&  // 0x005ca3d0; 0x00604a74
        _stricmp(zoneName, "nro") != 0 &&  // 0x005ca3d0; 0x00604a70
        _stricmp(zoneName, "thurgadinb") != 0 &&  // 0x005ca3d0; 0x00604a64
        _stricmp(zoneName, "mischiefplane") != 0 &&  // 0x005ca3d0; 0x00604a54
        _stricmp(zoneName, "growthplane") != 0 &&  // 0x005ca3d0; 0x00604a48
        _stricmp(zoneName, "necropolis") != 0 &&  // 0x005ca3d0; 0x00604a3c
        _stricmp(zoneName, "skyshrine") != 0 &&  // 0x005ca3d0; 0x00604a30
        _stricmp(zoneName, "sleeper") != 0) {  // 0x005ca3d0; 0x00604a28
        goto LAB_be0;
    }
    sprintf(zoneFilePath, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 372, zoneName);  // 0x005c5f6c; 0x00604a20
    sprintf(fileNameBuffer, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 372, zoneName);  // 0x005c5f6c; 0x00604a20
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);

LAB_be0:
    sprintf(zoneFilePath, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 364, zoneName);  // 0x005c5f6c; 0x00604a18
    sprintf(fileNameBuffer, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 364, zoneName);  // 0x005c5f6c; 0x00604a18
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);
    strcpy(fileNameBuffer, zoneName);  // 0x005c63c0
    strcpy(zoneFilePath, zoneName);  // 0x005c63c0
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    if (!LoadWorldFile(zoneFilePath, fileNameBuffer, 1, 0, 0)) {
        LastResult = 1;
        fdebug(strings_Chr2 + 56, zoneFilePath);   // 0x00564b10; 0x00604ac8
        build_token_string_PARAM((char*)(errorBuffer), (int)(STR_EVERQUEST_CANNOT_LOAD_THE_ZONE_FILE), (char*)(zoneFilePath), 0, 0, 0, 0, 0, 0, 0, 0);
        StartWorldDisplay_Bailout(errorBuffer);
    }

    fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 320);   // 0x00564b10; 0x006049ec
    s3dEnableActorDupRemoval();   // 0x007f9828
    if ((strcmp(zoneName, "timorous") != 0 ||  // 0x005c6940; 0x00604a74
         !DoesFileExist((const char*)((void*)(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 300)))) &&   // 0x006049d8
        LastResult == 0) {
        strcpy(zoneFilePath, zoneName);  // 0x005c63c0
        sprintf(fileNameBuffer, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 292);  // 0x005c5f6c; 0x006049d0
        fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
        LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 1);
        LastResult = zero;
    }

    s3dDisableActorDupRemoval();   // 0x007f981c
    if (LastResult == 0) {
        strcpy(zoneFilePath, zoneName);  // 0x005c63c0
        sprintf(fileNameBuffer, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 284);  // 0x005c5f6c; 0x006049c8
        fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
        LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 1);
        LastResult = zero;
    }

    strcpy(zoneFilePath, zoneName);  // 0x005c63c0
    strcat(zoneFilePath, strings_LoadWorldEnd + 280);  // 0x005c63d0; 0x0060464c
    strcpy(fileNameBuffer, zoneName);  // 0x005c63c0
    strcat(fileNameBuffer, strings_LoadWorldEnd + 280);  // 0x005c63d0; 0x0060464c
    s3dParsePatchLighting(1, 0);   // 0x007f9854
    fdebug(strings_Chr2 + 144, zoneFilePath);   // 0x00564b10; 0x00604b20
    LoadWorldFile(zoneFilePath, fileNameBuffer, 0, 0, 0);
    s3dParsePatchLighting(0, 0);   // 0x007f9854

    g_0x0079857c = 0.8f;
    g_0x00798578 = 0.625f;
    CollisionSphereRadius = 1.0f;
    CollisionSphere = t3dCreateSphere(1.0f);   // 0x007f98d8
    float* camLoc = &CameraY;
    CameraZ = 9.0f;
    CameraY = 0.0f;
    CameraX = 0.0f;
    CameraHeading = 0.0f;
    CameraPitch = 0.0f;
    CameraRoll = 0.0f;
    int camRes = _imp__t3dSetCameraLocation(World, Camera, camLoc);  // 0x007f9ae4
    if (camRes != 0) {
        fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 236, camRes);   // 0x00564b10; 0x00604998
    }

    fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 196);   // 0x00564b10; 0x00604970
    strcpy(lightName, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 184);  // 0x005c63c0; 0x00604964
    Fn_clight mkLight = _imp__t3dDefineLight;  // 0x007f9944
    g_0x0063be6c = 1.0f;
    g_0x0063be70 = 0.9f;   // 0x005e8548
    g_0x0063be74 = 0.8f;   // 0x005e8544
    g_0x0063be78 = 0.8f;   // 0x005e8544
    g_0x0063be7c = 0.9f;   // 0x005e8548
    g_0x0063be80 = 1.0f;
    MyLightDefinition = mkLight(World, lightName, 1, g_0x006028c0, 0, 500, 1);
    lightDefParam = 1.0f;
    lightColor[0] = 1.0f;
    lightColor[1] = 1.0f;
    lightColor[2] = 1.0f;
    SunLightDefinition = mkLight(World, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 168, 1, &lightDefParam, 0, 0x1e, 1);   // 0x00604954
    _imp__t3dSetLightDefinitionColorIntensityList(SunLightDefinition, lightColor);  // 0x007f9b40
    int lightHandle = t3dCreateLight(World, SunLightDefinition);   // 0x007f98c4
    float lightAxis = g_0x005e8540;
    SunLight = lightHandle;
    lightDir[0] = lightAxis;
    lightDir[1] = 0.0f;
    lightDir[2] = lightAxis;
    SunDirectionalLight = t3dCreateDirectionalLight(World, SunLight, lightDir);   // 0x007f98bc
    t3dSetDirectionalLightStaticSceneInfluenceFlag(SunDirectionalLight);   // 0x007f9b2c
    t3dSetDirectionalLightDynamicSceneInfluenceFlag(SunDirectionalLight);   // 0x007f9b24
    Fn_i_i numLights = t3dGetWorldNumRegions;   // 0x007f9a4c
    zoneId = 0;
    if (numLights(World) > 0) {
        do {
            t3dAddDirectionalLightToRegion(World, SunDirectionalLight, zoneId);   // 0x007f988c
            zoneId++;
        } while (zoneId < numLights(World));
    }

    fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 132);   // 0x00564b10; 0x00604930
    if (NameFont == 0) {
        NameFont = s3dCreateFontTexture(World, strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 120, "Arial", 0x14, 0, 0x80);   // 0x007f9804; 0x00602244; 0x00604924
        if (NameFont == 0) {
            fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe + 68);   // 0x00564b10; 0x006048f0
        }
    }

    InitCommonLights();
    t3dSetRenderContextZBuffering(RenderContext, 1);   // 0x007f9b9c
    int dispBase = RenderContext;
    Unknown0054 = zero;
    g_0x0063b924 = dispBase;
    g_0x0063b920 = World;
    g_0x0063b928 = Camera;
    fdebug(strings_StartWorld7ExecutedSomeMoreCodeAndStopRe);   // 0x00564b10; 0x006048ac
    CreatePartEffects();   // 0x004d7397
    t3dSetWorldTime(World, EqGetTime());   // 0x007f9bb0
    WorldDisplayStarted = 1;
    s3dSetDynamicLOD(1, 1.0f, 100.0f);   // 0x007f986c
    {
        float fog;
        if (strcmp(zoneName, "sharvahl") == 0)  // 0x005c6940; 0x006048a0
            fog = 200.0f;   // 0x005e8538
        else if (strcmp(zoneName, "shadowhaven") == 0)  // 0x005c6940; 0x00604894
            fog = 300.0f;   // 0x005e8534
        else
            fog = g_0x005e8530;
        SetActorYon(fog);   // 0x004aca90
    }
    g_pEqSoundManager->SetCurrentZone(zoneName); // 0x004d5512
    WorldLoaded = 1;
    if (_stricmp(zoneName, "load") != 0 &&  // 0x005ca3d0; 0x0060488c
        _stricmp(zoneName, "load2") != 0) {  // 0x005ca3d0; 0x00604884
        strcpy((char*)g_0x00807aa8, zoneName);  // 0x005c63c0; 0x00807aa8
    }

    fdebug(strings_StartWorldDone + 140);   // 0x00564b10; 0x00604848
    if (g_PCNames != 0)
        TurnCharacterNameSpritesOn();
    else
        TurnCharacterNameSpritesOff();
    if (g_0x00798af8 != 0)
        TurnNPCNameSpritesOff();
    else
        TurnNPCNameSpritesOn();
    fdebug(strings_StartWorldDone + 24);   // 0x00564b10; 0x006047d4
    TurnInfravisionEffectOff();
    t3dTranslateZonesToRegionEnvironmentFlags(World);   // 0x007f9bbc
    if (g_ShowGrass != 0) {
        g_pDisplay->loadGrassObjects(zoneName);
        g_GrassLoaded = 1;
    }
    g_pDisplay->SetSkyBackground();
    fdebug(strings_StartWorldDone, zoneName);   // 0x00564b10; 0x006047bc
}
