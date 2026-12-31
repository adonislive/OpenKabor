#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0056fe10 CSidlScreenWnd_StoreIniInfo
// this=ESI

#pragma optimize("t", on)

#include "EQMisc.h"   // g_UseIniFile
extern "C" char g_0x0062a78c;                                       // m_useIniFile
void __cdecl GetEQScreenRes(int* widthPtr, int* heightPtr);   // definer's C++ declaration; 0x004375bd
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

extern "C" char g_0x005fc66c[];   // "%s"
extern "C" char strings_False[];   // "off"; 0x005fb6e8

#include "CSidlScreenWnd.h"

void CSidlScreenWnd::StoreIniInfo()   // 0x0056fe10
{
    int stash[3];   // [0]=X1, [1]=screenW, [2]=screenH
    int width;
    int Y1;
    int height;
    int r;
    int bslot;
    char value[256];
    char section[256];

    if (!g_UseIniFile) return;   // 0x0062a78c

    if (IsMinimized) {
        stash[0] = LocationPlaceholder.left;
        width  = LocationPlaceholder.right - LocationPlaceholder.left;
        Y1     = LocationPlaceholder.top;
        height = LocationPlaceholder.bottom - LocationPlaceholder.top;
    } else {
        stash[0] = Location.left;
        width  = Location.right - Location.left;
        Y1     = Location.top;
        height = Location.bottom - Location.top;
    }

    GetEQScreenRes(&stash[1], &stash[2]);   // 0x004375bd

    if ((int)ParentWnd != 0) return;            // [this+0x1c]
    if (!GetUIIniFilename()) return;   // 0x00437481

    if ((int)EnableINIStorage & 1) {
        sprintf(section, "XPos%dx%d", stash[1], stash[2]);  // 0x005c5f6c; 0x0062a848
        sprintf(value, "%d", stash[0]);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), section, value);   // 0x004374fa
        sprintf(section, "YPos%dx%d", stash[1], stash[2]);  // 0x005c5f6c; 0x0062a83c
        sprintf(value, "%d", Y1);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), section, value);   // 0x004374fa
    }

    if ((int)EnableINIStorage & 2) {
        sprintf(value, "%d", width);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Width", value);   // 0x004374fa; 0x005fea4c
        sprintf(value, "%d", height);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Height", value);  // 0x004374fa; 0x005fea44
    }

    if ((int)EnableINIStorage & 0x10) {
        r = (unsigned short)(BGTint >> 16) & 0xff;
        *(unsigned char*)&stash[0] = (unsigned char)(BGTint >> 8);
        *(unsigned char*)&bslot    = (unsigned char)BGTint;
        sprintf(value, "%d", r);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "BGTint.red", value);   // 0x004374fa; 0x0062a828
        sprintf(value, "%d", stash[0] & 0xff);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "BGTint.green", value);  // 0x004374fa; 0x0062a818
        sprintf(value, "%d", bslot & 0xff);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "BGTint.blue", value);  // 0x004374fa; 0x0062a80c
    }

    if ((int)EnableINIStorage & 8) {
        const char* fadesStr = Fades ? "true" : strings_False;   // 0x005fb6d0; 0x005fb6e8
        sprintf(value, g_0x005fc66c, fadesStr);  // 0x005c5f6c
        SaveToUIIniFile(INIStorageName.operator char*(), "Fades", value);  // 0x004374fa; 0x0062a804
        sprintf(value, "%d", (int)FadeDelay);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Delay", value);  // 0x004374fa; 0x005fdca0
        sprintf(value, "%d", (int)FadeDuration);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Duration", value);  // 0x004374fa; 0x005fdca8
        sprintf(value, "%d", (int)UnfadedAlpha);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Alpha", value);  // 0x004374fa; 0x005fdcb4
        sprintf(value, "%d", (int)FadedAlpha);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "FadeToAlpha", value);  // 0x004374fa; 0x005fdcbc
    }

    const char* lockedStr = IsLocked ? "true" : strings_False;   // 0x005fb6d0; 0x005fb6e8
    sprintf(value, g_0x005fc66c, lockedStr);  // 0x005c5f6c
    SaveToUIIniFile(INIStorageName.operator char*(), "Locked", value);  // 0x004374fa; 0x0062a7fc
}
