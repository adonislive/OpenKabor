#include "EQ_PC.h"
#include <string.h>  // _strnicmp, strcpy, strncpy, strcat, memset, strcspn (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
extern "C" char g_0x008079a4;  // server name string
extern char g_0x008079ac; // short label
// 0x00406b8f CBazaarWnd_CreateBZRIniFilename
// PPC's and MMOBUGS's list's name; ours: InitializeBazaarSearchFilePath. It builds .\BZR_<name>_<server> into IniPath.
// Caller: CBazaarWnd::Init 0x00406aef.
// __thiscall (ECX=this), no stack args, RET 0
// EBP frame, 2x 256B local buffers
// EBX = zero cache (8 uses), ESI = cached g_0x008079a4 ptr

int __cdecl UTF8_hexString(char* sourceBytes, char* hexOutputBuffer);   // definer's C++ declaration; 0x00555fb9
void* __cdecl UTF8_strncpy(char* dest, char* src, int maxLen);   // definer's C++ declaration; 0x00555b2a


#pragma optimize("y", off)
#include "CBazaarWnd.h"
#include "EQMisc.h"   // g_LocaleIndex
void CBazaarWnd::CreateBZRIniFilename()   // 0x00406b8f
{
    int zero = 0;
    char charNameBuffer[256];
    char serverNameBuffer[256];
    char* bazaarFilePath = (char*)&IniPath;

    *bazaarFilePath = (char)zero;

    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo == (EQ_PC*)zero) return;

    if (g_LocaleIndex == zero) {
        strcpy(charNameBuffer, charInfo->Name);  // 0x005c63c0
    } else {
        UTF8_hexString(charInfo->Name, charNameBuffer);   // 0x00555fb9
    }
    sprintf(bazaarFilePath, ".\\BZR_%s_", charNameBuffer);  // 0x005c5f6c; 0x005fbb74

    if (_strnicmp(&g_0x008079a4, "eqworld", 7) == 0) {  // 0x005d6660; 0x005fbb6c
        strncpy(charNameBuffer, &g_0x008079ac, 3);  // 0x005c6f90
        charNameBuffer[3] = (char)zero;
        if (charNameBuffer[2] == '.') {
            charNameBuffer[2] = (char)zero;
        }
    } else {
        serverNameBuffer[0] = (char)zero;
        strcspn(&g_0x008079a4, ".");  // 0x005c70c0; 0x005fbb68 "."
        memset(serverNameBuffer, zero, 0x100);  // 0x005c6810
        UTF8_strncpy(serverNameBuffer, &g_0x008079a4, 8);   // 0x00555b2a
        if (g_LocaleIndex == zero) {
            strcpy(charNameBuffer, serverNameBuffer);  // 0x005c63c0
        } else {
            UTF8_hexString(serverNameBuffer, charNameBuffer);   // 0x00555fb9
        }
    }
    strcat(bazaarFilePath, charNameBuffer);  // 0x005c63d0
    strcat(bazaarFilePath, ".ini");  // 0x005c63d0; 0x005fbb60
}
#pragma optimize("y", on)
