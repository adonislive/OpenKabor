#include "EQ_PC.h"
#include <string.h>  // _strnicmp, strncpy, strcat, memset, strcspn (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
// 0x0053c821 CEverQuest::CreateIniFilenames
// Source shape: the strnicmp branch is flipped.

int __cdecl UTF8_convertToCodePage(unsigned int codePage, char* src, char* dest, int maxChars);   // definer's C++ declaration; 0x00555f60
void* __cdecl UTF8_strncpy(char* dest, char* src, int maxLen);   // definer's C++ declaration; 0x00555b2a

#include "CEverQuest.h"


#include "EQMisc.h"   // g_LocaleIndex
extern char strings_S05uS[];   // 0x00611e50 (the block; uses below at offsets into it)
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
extern char g_0x008079ac;   // 0x008079ac
extern "C" char g_0x008079a4[];   // 0x008079a4
void CEverQuest::CreateIniFilenames()   // 0x0053c821
{
    char buf[256];      // [ebp-256]
    char tempBuf[256];  // [ebp-512]

    UIIniFilename[0] = 0;
    if (g_pCharInfo) {
        int codePage;
        if (g_pCharInfo->Deity == DEITY_MNPC) {
            codePage = 0x4e4;
            switch (g_LocaleIndex) {
                case 1: codePage = 0x3b5; break;
                case 2: codePage = 0x3b6; break;
                case 3: codePage = 0x3a4; break;
                case 6: codePage = 0x3a8; break;
            }

            short classId = g_pCharInfo->Class;
            UTF8_convertToCodePage(codePage,   // 0x00555f60
                g_pEverQuest->GetClassDesc(classId), // 0x0052d5f1
                buf, 0x100);
            sprintf(UIIniFilename, strings_InitWorldDone + 124, buf);  // 0x005c5f6c; 0x00612e98
            sprintf(CustomIniFilename, strings_InitWorldDone + 112, buf);  // 0x005c5f6c; 0x00612e8c
            sprintf(LogFilename, strings_InitWorldDone + 96, buf);  // 0x005c5f6c; 0x00612e7c
        } else {
            codePage = 0x4e4;
            switch (g_LocaleIndex) {
                case 1: codePage = 0x3b5; break;
                case 2: codePage = 0x3b6; break;
                case 3: codePage = 0x3a4; break;
                case 6: codePage = 0x3a8; break;
            }

            UTF8_convertToCodePage(codePage, g_pCharInfo->Name, buf, 0x100);   // 0x00555f60
            sprintf(UIIniFilename, strings_InitWorldDone + 84, buf);  // 0x005c5f6c; 0x00612e70
            sprintf(CustomIniFilename, strings_InitWorldDone + 76, buf);  // 0x005c5f6c; 0x00612e68
            sprintf(LogFilename, strings_InitWorldDone + 64, buf);  // 0x005c5f6c; 0x00612e5c
        }

        if (_strnicmp(g_0x008079a4, "eqworld", 7) == 0) {  // 0x005d6660; 0x008079a4; 0x005fbb6c
            strncpy(buf, &g_0x008079ac, 3);  // 0x005c6f90; 0x008079ac
            buf[3] = 0;
            if (buf[2] == '.') {
                buf[2] = 0;
            }
        } else {
            tempBuf[0] = 0;
            strcspn(g_0x008079a4, ".");  // 0x005c70c0; 0x008079a4; 0x005fbb68
            memset(tempBuf, 0, 0x100);  // 0x005c6810
            UTF8_strncpy(tempBuf, g_0x008079a4, 8);   // 0x00555b2a; 0x008079a4

            codePage = 0x4e4;
            switch (g_LocaleIndex) {
                case 1: codePage = 0x3b5; break;
                case 2: codePage = 0x3b6; break;
                case 3: codePage = 0x3a4; break;
                case 6: codePage = 0x3a8; break;
            }

            UTF8_convertToCodePage(codePage, tempBuf, buf, 0x100);   // 0x00555f60
        }

        strcat(UIIniFilename, buf);  // 0x005c63d0
        strcat(UIIniFilename, ".ini");  // 0x005c63d0; 0x005fbb60
        strcat(CustomIniFilename, buf);  // 0x005c63d0
        strcat(CustomIniFilename, ".ini");  // 0x005c63d0; 0x005fbb60
        strcat(LogFilename, buf);  // 0x005c63d0
        strcat(LogFilename, strings_S05uS + 12);  // 0x005c63d0; 0x00611e5c

        IniFilenamesReady = 1;
        LogFilenameReady = 1;
    }
}
