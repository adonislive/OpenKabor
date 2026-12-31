// 0x004a44f4 CDisplay_InitWorld

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CDisplay.h"
extern "C" {

// ---- byte / int globals ----
extern int g_0x00799770;  // languageId
extern char          g_0x0063b920;   // sky

// ---- string constants ----
extern char g_0x005fb6b4[];

// ---- direct callees ----
#include "CEverQuest.h"   // DoLoadScreenProgressBar 0x0054494f is CEverQuest's varargs member

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
void  EQPlayer_GetPCActorTag(char*, unsigned short, unsigned char);   // 0x00509646


// ---- indirect callees (function-pointer globals) ----
extern __declspec(dllimport) void __stdcall GlobalMemoryStatus(void*);              // 0x005e3160 GlobalMemoryStatus
extern __declspec(dllimport) int  __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*); // 0x005e3218 GetPrivateProfileStringA
extern __declspec(dllimport) int  __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA

}
int GetEQClientIniFlag(char*, char*, char*);   // 0x0055b947 (C++ linkage, as Mac's; outside the extern "C" block)
extern unsigned int g_0x006028d4[]; // PTR_LAB_006028d4 -- a 4804-byte RGB palette, not code addresses (was extern char)
extern unsigned char g_0x0063d6d8; // g_bLoadWorldCache
extern int g_0x00798ae0; // DrawTheSky_SkyLayers
extern int g_0x00798b20; // EverQuest_ptr_plus_376
void __cdecl SetEQClientIniFlag(char* section, char* key, char* value);   // definer's C++ declaration; 0x0055b9bf
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10 // extern "C"

struct MEMSTATUS {
    unsigned int dwLength;
    unsigned int dwMemoryLoad;
    unsigned int dwTotalPhys;
    unsigned int dwAvailPhys;
    unsigned int dwTotalPageFile;
    unsigned int dwAvailPageFile;
    unsigned int dwTotalVirtual;
    unsigned int dwAvailVirtual;
};

#include "EQMisc.h"   // g_LocaleIndex
#include "EQGfx_Dx8.h"   // t3dLoadCachedWorld, t3dWorldLoadOptimization, t3dInitSky, ...
extern int g_0x007cf210;   // 0x007cf210



#pragma optimize("y", off)
// 0x004a44f4
void CDisplay::InitWorld()
{
    int       progressBarValue;
    int       modelIndex;
    int*      genderIndex;
    int       optimizationLevel;
    char      sourceFilePath[64];
    char      destFilePath[64];
    int       loadedModelCount;
    MEMSTATUS memoryStatus;
    char      iniBuffer[32];
    int       tempValue;
    int       physicalMemoryMB;

    if (g_0x0063d6d8 == 1 && t3dLoadCachedWorld(".\\WORLDCACHE.BIN", World) == 0)   // 0x007f9bd8; 0x0060412c
        return;

    strcpy(sourceFilePath, "GlobalFroglok_chr");  // 0x005c63c0; 0x00604118
    strcpy(destFilePath, "GlobalFroglok_chr");  // 0x005c63c0; 0x00604118
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "GlobalSKE_chr2");  // 0x005c63c0; 0x00604108
    strcpy(destFilePath, "GlobalSKE_chr2");  // 0x005c63c0; 0x00604108
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "GlobalDRK_chr");  // 0x005c63c0; 0x006040f8
    strcpy(destFilePath, "GlobalDRK_chr");  // 0x005c63c0; 0x006040f8
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "GlobalONT_chr");  // 0x005c63c0; 0x006040e8
    strcpy(destFilePath, "GlobalONT_chr");  // 0x005c63c0; 0x006040e8
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "Global_obj");  // 0x005c63c0; 0x006040dc
    strcpy(destFilePath, "Global_obj");  // 0x005c63c0; 0x006040dc
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);

    g_pEverQuest->DoLoadScreenProgressBar(2, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip");  // 0x005c63c0; 0x006040ac
    strcpy(destFilePath, "GEquip");  // 0x005c63c0; 0x006040ac
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    g_pEverQuest->DoLoadScreenProgressBar(4, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip8");  // 0x005c63c0; 0x006040a4
    strcpy(destFilePath, "GEquip8");  // 0x005c63c0; 0x006040a4
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    g_pEverQuest->DoLoadScreenProgressBar(4, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip2");  // 0x005c63c0; 0x0060409c
    strcpy(destFilePath, "GEquip2");  // 0x005c63c0; 0x0060409c
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    g_pEverQuest->DoLoadScreenProgressBar(7, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip5");  // 0x005c63c0; 0x00604094
    strcpy(destFilePath, "GEquip5");  // 0x005c63c0; 0x00604094
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    g_pEverQuest->DoLoadScreenProgressBar(0xa, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip4");  // 0x005c63c0; 0x0060408c
    strcpy(destFilePath, "GEquip4");  // 0x005c63c0; 0x0060408c
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    g_pEverQuest->DoLoadScreenProgressBar(0xc, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    strcpy(sourceFilePath, "GEquip3");  // 0x005c63c0; 0x00604084
    strcpy(destFilePath, "GEquip3");  // 0x005c63c0; 0x00604084
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "sky");  // 0x005c63c0; 0x00604080
    strcpy(destFilePath, "sky");  // 0x005c63c0; 0x00604080
    progressBarValue = 0xe;
    g_pEverQuest->DoLoadScreenProgressBar(0xe, "Loading %s", "Character Equipment Files");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x006040c0
    if (LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0) == 0)
        fdebug("ERROR: Unable to load Sky Equip.\n");   // 0x00564b10; 0x0060405c
    fdebug("Sky done.\n");   // 0x00564b10; 0x00604050
    g_pEverQuest->ProcessMBox(); // 0x0052864f

    memoryStatus.dwLength = 0x20;
    GlobalMemoryStatus(&memoryStatus); // 0x005e3160
    physicalMemoryMB = (memoryStatus.dwTotalPhys + 0xfffff) >> 0x14;
    if (physicalMemoryMB >= 0x200) {
        optimizationLevel = GetEQClientIniFlag(g_0x005fb6b4, "LoadSocialAnimations", "TRUE");   // 0x0055b947; 0x00604038; 0x00603d60
    } else {
        optimizationLevel = GetEQClientIniFlag(g_0x005fb6b4, "LoadSocialAnimations", "FALSE");   // 0x0055b947; 0x00604038; 0x00603da4
        if (physicalMemoryMB <= 0x80 && g_LocaleIndex != 0)
            SetEQClientIniFlag(g_0x005fb6b4, "AllLuclinPcModelsOff", "TRUE");   // 0x0055b9bf; 0x00603d8c; 0x00603d60
    }

    tempValue = 1;
    if (optimizationLevel == 1)
        t3dWorldLoadOptimization(5);   // 0x007f9bdc
    else
        t3dWorldLoadOptimization(7);   // 0x007f9bdc

    modelIndex = 0;
    loadedModelCount = 0;
    do {
        if (tempValue > 0xc)
            tempValue = (((tempValue >= 0x80) - 1) & 0xfffffffe) + 0x82;
        genderIndex = (int*)0;
        do {
            if (ShouldLoadNewPcModel(tempValue, (int)genderIndex))
                modelIndex++;
            genderIndex = (int*)((int)genderIndex + 1);
        } while ((int)genderIndex < 2);
        tempValue++;
    } while (tempValue <= 0x82);

    if (modelIndex > 0)
        g_pEverQuest->DoLoadScreenProgressBar(0xe, "Loading %s", "Player Character Models");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00604020
    else
        progressBarValue = 0x22;

    modelIndex = 1;
    do {
        if (modelIndex > 0xc)
            modelIndex = (((modelIndex >= 0x80) - 1) & 0xfffffffe) + 0x82;
        genderIndex = (int*)0;
        do {
            if (ShouldLoadNewPcModel(modelIndex, (int)genderIndex)) {
                EQPlayer_GetPCActorTag((char*)&memoryStatus, modelIndex, (int)genderIndex);   // 0x00509646
                g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Player Character Models");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00604020
                sprintf(sourceFilePath, "global%s_chr2", &memoryStatus);  // 0x005c5f6c; 0x00604010
                strcpy(destFilePath, sourceFilePath);  // 0x005c63c0
                LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
                sprintf(sourceFilePath, "global%s_chr", &memoryStatus);  // 0x005c5f6c; 0x00604000
                strcpy(destFilePath, sourceFilePath);  // 0x005c63c0
                if (LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0) != 0) {
                    if (modelIndex == 0x82) {
                        if (genderIndex == (int*)0 || GetNewPCIniFlag(0x82, 0) == 0) {
                            strcpy(sourceFilePath, "VEquip");  // 0x005c63c0; 0x00603ff8
                            strcpy(destFilePath, "VEquip");  // 0x005c63c0; 0x00603ff8
                            LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
                        }
                    } else {
                        LuclinModelsEnabled = 1;
                    }
                }
                loadedModelCount++;
                progressBarValue += 2;
            }
            genderIndex = (int*)((int)genderIndex + 1);
        } while ((int)genderIndex < 2);
        modelIndex++;
    } while (modelIndex <= 0x82);

    if (optimizationLevel == 1)
        t3dWorldLoadOptimization(4);   // 0x007f9bdc
    else
        t3dWorldLoadOptimization(6);   // 0x007f9bdc

    if (GetEQClientIniFlag(g_0x005fb6b4, "UseLuclinElementals", "TRUE") == 1) {   // 0x0055b947; 0x00603fe4; 0x00603d60
        progressBarValue += 2;
        g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Global NPC Models");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fd0
        strcpy(sourceFilePath, "Global5_chr2");  // 0x005c63c0; 0x00603fc0
        strcpy(destFilePath, "Global5_chr2");  // 0x005c63c0; 0x00603fc0
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
        strcpy(sourceFilePath, "Global5_chr");  // 0x005c63c0; 0x00603fb4
        strcpy(destFilePath, "Global5_chr");  // 0x005c63c0; 0x00603fb4
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    }

    progressBarValue += 5;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
    if (LuclinModelsEnabled == 1) {
        progressBarValue += 2;
        g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
        strcpy(sourceFilePath, "LGEquip_amr2");  // 0x005c63c0; 0x00603f90
        strcpy(destFilePath, "LGEquip_amr2");  // 0x005c63c0; 0x00603f90
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
        strcpy(sourceFilePath, "LGEquip_amr");  // 0x005c63c0; 0x00603f84
        strcpy(destFilePath, "LGEquip_amr");  // 0x005c63c0; 0x00603f84
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
        progressBarValue += 2;
        g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
        strcpy(sourceFilePath, "LGEquip2");  // 0x005c63c0; 0x00603f78
        strcpy(destFilePath, "LGEquip2");  // 0x005c63c0; 0x00603f78
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
        strcpy(sourceFilePath, "LGEquip");  // 0x005c63c0; 0x00603f70
        strcpy(destFilePath, "LGEquip");  // 0x005c63c0; 0x00603f70
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    }

    t3dWorldLoadOptimization(0);   // 0x007f9bdc
    progressBarValue += 3;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
    if (GetNewPCIniFlag(0x82, 0) == 0 || GetNewPCIniFlag(0x82, 1) == 0) {
        EQTRACE("Loading low poly Vah Shir globals...\n");   // 0x00402314; 0x00603f48
        strcpy(sourceFilePath, "GEquip6");  // 0x005c63c0; 0x00603f40
        strcpy(destFilePath, "GEquip6");  // 0x005c63c0; 0x00603f40
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
        strcpy(sourceFilePath, "Global7_chr");  // 0x005c63c0; 0x00603f34
        strcpy(destFilePath, "Global7_chr");  // 0x005c63c0; 0x00603f34
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    }
    strcpy(sourceFilePath, "Global6_chr2");  // 0x005c63c0; 0x00603f24
    strcpy(destFilePath, "Global6_chr2");  // 0x005c63c0; 0x00603f24
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    strcpy(sourceFilePath, "Global6_chr");  // 0x005c63c0; 0x00603f18
    strcpy(destFilePath, "Global6_chr");  // 0x005c63c0; 0x00603f18
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    progressBarValue += 3;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
    strcpy(sourceFilePath, "Global4_chr");  // 0x005c63c0; 0x00603f0c
    strcpy(destFilePath, "Global4_chr");  // 0x005c63c0; 0x00603f0c
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    progressBarValue += 3;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Armor and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603fa0
    strcpy(sourceFilePath, "Global_chr");  // 0x005c63c0; 0x00603f00
    strcpy(destFilePath, "Global_chr");  // 0x005c63c0; 0x00603f00
    if (LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0) == 0) {
        LastResult = 0;
        strcpy(sourceFilePath, "CHEquip");  // 0x005c63c0; 0x00603ef8
        strcpy(destFilePath, "CHEquip");  // 0x005c63c0; 0x00603ef8
        LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    }

    if (LuclinModelsEnabled == 0 ||
        GetEQClientIniFlag(g_0x005fb6b4, "LoadVeliousArmorsWithLuclin", "FALSE") == 1) {   // 0x0055b947; 0x00603edc; 0x00603da4
        progressBarValue += 5;
        g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Velious Textures");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603ec8
        modelIndex = 0x11;
        genderIndex = &g_0x007cf210;   // 0x007cf210
        do {
            sprintf((char*)&memoryStatus, "LoadArmor%d", modelIndex);  // 0x005c5f6c; 0x00603eac
            GetPrivateProfileStringA(g_0x005fb6b4, (char*)&memoryStatus, "*NULL*", iniBuffer, 0x20, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8, 0x005fbec0
            if (iniBuffer[0] == '*') {
                WritePrivateProfileStringA(g_0x005fb6b4, (char*)&memoryStatus, "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00603da4
LAB_zero:
                tempValue = 0;
            } else {
                if (iniBuffer[0] == 'F' || iniBuffer[0] == 'f' || iniBuffer[0] == '0')
                    goto LAB_zero;
                tempValue = 1;
            }
            *genderIndex = tempValue;
            if (tempValue == 1) {
                progressBarValue += 5;
                g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Velious Textures");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603ec8
                sprintf(sourceFilePath, "Global%d_amr", modelIndex);  // 0x005c5f6c; 0x00603eb8
                sprintf(destFilePath, "Global%d_amr", modelIndex);  // 0x005c5f6c; 0x00603eb8
                LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
            }
            genderIndex++;
            modelIndex++;
        } while ((int)genderIndex < (int)(&g_0x007cf210 + 7));   // 0x007cf22c
    }

    progressBarValue += 5;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Global Items and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603e90
    strcpy(sourceFilePath, "Global2_chr");  // 0x005c63c0; 0x00603e84
    strcpy(destFilePath, "Global2_chr");  // 0x005c63c0; 0x00603e84
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    progressBarValue += 2;
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue, "Loading %s", "Global Items and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603e90
    g_pEverQuest->DoLoadScreenProgressBar(progressBarValue + 3, "Loading %s", "Global Items and Equipment");   // 0x0054494f (varargs member: this pushed last); 0x006040b4; 0x00603e90
    strcpy(sourceFilePath, "Global3_chr");  // 0x005c63c0; 0x00603e78
    strcpy(destFilePath, "Global3_chr");  // 0x005c63c0; 0x00603e78
    LoadWorldFile(sourceFilePath, destFilePath, 0, 1, 0);
    fdebug("Global files loaded.\n");   // 0x00564b10; 0x00603e60
    tempValue = t3dInitSky(World, &g_0x0063b920, g_0x006028d4);   // 0x007f9a70
    if (tempValue == -0xc2c2) {
        fdebug("ERROR: Failed to init sky!\n");   // 0x00564b10; 0x00603e44
        g_Sky = 0;   // 0x00798ae0
    }
    g_pEverQuest->DoLoadScreenProgressBar(0x64, "Finished Loading World");   // 0x0054494f (varargs member: this pushed last); 0x00603e2c
    t3dEnableAutoMipMapping(g_MipMapping, g_MipMapping);   // 0x007f997c; 0x00798b20
    if (World == 0)
        World = t3dCreateWorld(Hwnd, 0);   // 0x007f98dc
    if (g_0x0063d6d8 == 1)
        t3dSaveCachedWorld(".\\WORLDCACHE.BIN", World);   // 0x007f9bd4; 0x0060412c
}
