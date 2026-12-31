#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat (the real C runtime header)
extern unsigned int g_0x00602730[];
// 0x004aa2ee GetDefaultUserDefinedColor



extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);

#pragma optimize("y", off)
extern "C" void __cdecl GetDefaultUserDefinedColor(int colorIndex, unsigned int* red, unsigned int* green, unsigned int* blue)   // 0x004aa2ee
{
    char keyBuf[32];
    char prefix[16];
    char valueBuf[16];

    if (colorIndex > 0x47 || colorIndex < 0)
        colorIndex = 0;
    *red = ((unsigned char*)g_0x00602730)[colorIndex * 4];
    int n = colorIndex + 1;
    *green = ((unsigned char*)g_0x00602730)[colorIndex * 4 + 1];   // 0x00602731 + a1 * 4: the green byte of entry a1
    *blue = ((unsigned char*)g_0x00602730)[colorIndex * 4 + 2];   // 0x00602732 + a1 * 4: the blue byte

    sprintf(prefix, (char*)"User_%d_", n);  // 0x005c5f6c; 0x005fdc94

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Red");  // 0x005c63d0; 0x005fdc90
    sprintf(valueBuf, (char*)"%d", *red);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Green");  // 0x005c63d0; 0x005fdc7c
    sprintf(valueBuf, (char*)"%d", *green);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

    strcpy(keyBuf, prefix);  // 0x005c63c0
    strcat(keyBuf, (char*)"Blue");  // 0x005c63d0; 0x005fdc74
    sprintf(valueBuf, (char*)"%d", *blue);  // 0x005c5f6c; 0x005fb348
    WritePrivateProfileStringA((char*)"TextColors", keyBuf, valueBuf, (char*)".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8
}
#pragma optimize("", on)
