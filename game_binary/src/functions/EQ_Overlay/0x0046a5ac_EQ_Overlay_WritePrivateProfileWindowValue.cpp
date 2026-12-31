
// 0x0046a5ac EQ_Overlay_WritePrivateProfileWindowValue
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
#pragma optimize("y", off)
#include "EQ_Overlay.h"
void EQ_Overlay::WritePrivateProfileWindowValue(char* section, char* key, int value) {   // 0x0046a5ac
    char buf[32];
    sprintf(buf, "%d", value);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA(section, key, buf, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8
}
#pragma optimize("", on)

