#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CDisplay.h"
// 0x004aa43d InitUserDefinedColors
// MMOBUGS's list (EQClasses.cpp:3496), Mac (__ZN8CDisplay21InitUserDefinedColorsEv) and PPC
// (InitUserDefinedColors__8CDisplayFv) name it, a CDisplay member there; ours was loadUserDefinedColors (with the recipe
// note: three duplicate default blocks for the tail merge in the middle).

extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(
    const char*, const char*, const char*, char*, int, const char*);

extern "C" void __cdecl GetDefaultUserDefinedColor(int, unsigned int*, unsigned int*, unsigned int*);   // 0x004aa2ee

// Left on purpose (measured): this is the Mac's CDisplay::InitUserDefinedColors() -- no arguments; each User_%d_ colour
// from eqclient.ini, else its default (GetDefaultUserDefinedColor 0x004aa2ee), through SetUserDefinedColor; only the ctor calls it.
// It stays a free cdecl function: declared in CDisplay.h as `static void InitUserDefinedColors()` (tried in two places), it and the
// ctor compile the same, but EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4, which includes CDisplay.h, compiles to other code of the same
// 0xD11 bytes.
extern "C" void __cdecl InitUserDefinedColors()   // 0x004aa43d
{
    int colorIndex;
    unsigned int redValue;
    unsigned int greenValue;
    unsigned int blueValue;
    int nextColorIndex;
    char colorKeyName[32];
    char userPrefix[16];
    char colorValueBuffer[256];

    colorIndex = 0;
    do {
        nextColorIndex = colorIndex + 1;
        sprintf(userPrefix, "User_%d_", nextColorIndex);  // 0x005c5f6c; 0x005fdc94
        strcpy(colorKeyName, userPrefix);  // 0x005c63c0
        strcat(colorKeyName, "Red");  // 0x005c63d0; 0x005fdc90
        GetPrivateProfileStringA("TextColors", colorKeyName, "*NULL*", colorValueBuffer, 0x100, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8, 0x005fbec0
        if (colorValueBuffer[0] == '*') {
            GetDefaultUserDefinedColor(colorIndex, &redValue, &greenValue, &blueValue);   // 0x004aa2ee
            goto LAB_setColor;
        }
        redValue = atoi(colorValueBuffer);  // 0x005c67f6
        strcpy(colorKeyName, userPrefix);  // 0x005c63c0
        strcat(colorKeyName, "Green");  // 0x005c63d0; 0x005fdc7c
        GetPrivateProfileStringA("TextColors", colorKeyName, "*NULL*", colorValueBuffer, 0x100, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8, 0x005fbec0
        if (colorValueBuffer[0] == '*') {
            GetDefaultUserDefinedColor(colorIndex, &redValue, &greenValue, &blueValue);   // 0x004aa2ee
            goto LAB_setColor;
        }
        greenValue = atoi(colorValueBuffer);  // 0x005c67f6
        strcpy(colorKeyName, userPrefix);  // 0x005c63c0
        strcat(colorKeyName, "Blue");  // 0x005c63d0; 0x005fdc74
        GetPrivateProfileStringA("TextColors", colorKeyName, "*NULL*", colorValueBuffer, 0x100, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8, 0x005fbec0
        if (colorValueBuffer[0] == '*') {
            GetDefaultUserDefinedColor(colorIndex, &redValue, &greenValue, &blueValue);   // 0x004aa2ee
            goto LAB_setColor;
        }
        blueValue = atoi(colorValueBuffer);  // 0x005c67f6
LAB_setColor:
        CDisplay::SetUserDefinedColor(colorIndex, redValue, greenValue, blueValue); // 0x004aa40e
        colorIndex = nextColorIndex;
    } while (colorIndex + 1 < 0x49);
}
