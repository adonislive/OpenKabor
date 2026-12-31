extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
#include <string.h>  // memcpy, strcpy, strcat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fwrite, fseek (the real C runtime header)
#include "EQMisc.h"   // in_game
extern int g_0x00798aec; // best guess: g_distortionEffectsEnabled
extern int g_0x00798b2c;

// 0x0053698a CEverQuest::saveOptions

extern "C" {
    extern float g_0x007f6f6c;   // defined in CEverQuest_data.cpp
    extern float g_0x007f6f70;   // defined in CEverQuest_data.cpp
    extern float g_0x007f6f74;   // defined in CEverQuest_data.cpp

    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 DebugPrint -- own pick-any copy
}

#include "CXStr.h"
typedef int (__cdecl *FopenFn)(const char*, const char*);
typedef void (__cdecl *FseekFn)(int, int, int);
typedef void (__cdecl *FwriteFn)(void*, int, int, int);
typedef void (__cdecl *FcloseFn)(int);

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

#pragma optimize("y", off)
#include "CEverQuest.h"
// Left on purpose (measured): 6 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00798c38[];   // 0x00798c38, its own symbol
extern "C" char g_0x00798acc[];   // 0x00798acc
extern int g_0x00798c30;   // 0x00798c30 (the block; uses below at offsets into it)
extern int g_0x007996f8;   // 0x007996f8
extern int g_0x00798c1c;   // 0x00798c1c
extern "C" char strings_SpellParticleNearClipPlane[];   // 0x006128fc
extern "C" char strings_EqOptions1[];   // 0x00612978
extern "C" char g_0x007996dc[];   // 0x007996dc
void CEverQuest::saveOptions()   // 0x0053698a
{
    if g_LeaveWorld return;   // 0x00799777
    if (!in_game) return;
    if g_ZoneServer return;   // 0x00799776
    char filePath[128];
    strcpy(filePath, strings_EqOptions1);  // 0x005c63c0; 0x00612978
    strcat(filePath, ".opt");  // 0x005c63d0; 0x00612970
    int fp = ((FopenFn)fopen)(filePath, "wb");  // 0x005c7486; cast kept on purpose (measured): without it the value does not convert to this type (C2440); 0x005fd16c
    if (!fp) {
        EQTRACE(strings_SpellParticleNearClipPlane + 76);   // 0x00402314; 0x00612948
        return;
    }
    memcpy((void*)&g_0x00798c1c, (void*)g_0x007996dc, 0x1c);  // 0x005c6c50; 0x00798c1c; 0x007996dc
    memcpy((void*)g_0x00798c38, (void*)&g_0x007996f8, 0x1c);  // 0x005c6c50; 0x007996f8; 0x00798c38
    g_0x00798b2c = -42;
    g_0x00798aec = -42;
    ((FseekFn)fseek)(fp, 0, 0);  // 0x005c7b34; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    ((FwriteFn)fwrite)((void*)g_0x00798acc, 0xb88, 1, fp);  // 0x005c7499; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00798acc
    ((FcloseFn)fclose)(fp);  // 0x005c72c1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    CXStr str;
    ((CXStr*)(&str.rep))->PrintString("%f", (double)g_SpellParticleDensity);   // 0x007f6f6c; 0x0060c930
    WritePrivateProfileStringA((char*)0x5fb6b4, strings_SpellParticleNearClipPlane + 52, ((CXStr*)(&str))->operator char*(), (char*)0x5fb6d8); // 0x00577e80; 0x00612930
    ((CXStr*)(&str.rep))->PrintString("%f", (double)g_SpellParticleOpacity);   // 0x007f6f70; 0x0060c930
    WritePrivateProfileStringA((char*)0x5fb6b4, strings_SpellParticleNearClipPlane + 28, ((CXStr*)(&str))->operator char*(), (char*)0x5fb6d8); // 0x00577e80; 0x00612918
    ((CXStr*)(&str.rep))->PrintString("%f", (double)g_SpellParticleNearClipPlane);   // 0x007f6f74; 0x0060c930
    WritePrivateProfileStringA((char*)0x5fb6b4, strings_SpellParticleNearClipPlane, ((CXStr*)(&str))->operator char*(), (char*)0x5fb6d8); // 0x00577e80; 0x006128fc
}
#pragma optimize("y", on)
