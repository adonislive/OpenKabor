
// 0x0046a53e EQ_Overlay_GetPrivateProfileWindowValue
// PPC's name (GetPrivateProfileWindowValue__10EQ_OverlayFPcPci); Mac has none, but Mac and PPC both name its partner
// WritePrivateProfileWindowValue, ours at 0x0046a5ac. Ours: GetConfigIntValueWithDefault. It reads an int from the ini
// file, writing the default there when the key is missing. Caller: EQ_Main::EQ_Main 0x0046bf09 (278 calls).
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*); // 0x005e3218 GetPrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
#include <stdio.h>  // sprintf (the real C runtime header)
#pragma optimize("y", off)
#include "EQ_Overlay.h"
int EQ_Overlay::GetPrivateProfileWindowValue(char* section, char* key, int defaultVal) {   // 0x0046a53e
    char buf[32];
    int def = defaultVal;
    GetPrivateProfileStringA(section, key, "*NULL*", buf, 32, ".\\eqclient.ini"); // 0x005e3218; 0x005fbec0; 0x005fb6d8
    if(buf[0] == '*') {
        sprintf(buf, "%d", def);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA(section, key, buf, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8
    } else {
        def = atoi(buf);  // 0x005c67f6
        if(!def) def = defaultVal;
    }
    return def;
}
#pragma optimize("", on)

// was here: a copy of EQ_Columns::GetNextBlock (0x004cbe13, its own file EQ_Columns/0x004cbe13_...) as stub_gnb::g_0x004cbe13;
// its name had no referencer and it spelled _g_0x004f36a8, which no file defines (not-in-audit unit).
