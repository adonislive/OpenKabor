#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat (the real C runtime header)
#include "CDisplay.h"
// 0x0042c92b COptionsWnd_SaveColors
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);
#pragma optimize("y", off)
#include "COptionsWnd.h"
void COptionsWnd::SaveColors(int colorIndex, int r, int g, int b)   // 0x0042c92b
{
    char keyBuf[32];
    char prefix[16];
    char valueBuf[16];

    CDisplay::SetUserDefinedColor(colorIndex, r, g, b); // 0x004aa40e

    sprintf(prefix, (char*)"User_%d_", colorIndex + 1);  // 0x005c5f6c; 0x005fdc94

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Red");  // 0x005c63d0; 0x005fdc90
    sprintf(valueBuf, (char*)"%d", r);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Green");  // 0x005c63d0; 0x005fdc7c
    sprintf(valueBuf, (char*)"%d", g);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Blue");  // 0x005c63d0; 0x005fdc74
    sprintf(valueBuf, (char*)"%d", b);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8
}
#pragma optimize("", on)
