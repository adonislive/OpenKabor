#include "Mp3Manager.h"
#include "EqSoundManager.h"
#include "CMusicPlayerWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0042927d CMusicPlayerWnd_StoreIniInfo
extern "C" int g_0x005fc66c;        // format string 1

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

#include "CXStr.h"


#pragma optimize("y", off)
// 0x0042927d
void CMusicPlayerWnd::StoreIniInfo()
{
    char buffer[256];
    int n;
    unsigned char flag = 1;
    if (g_pEqSoundManager->Mp3Mgr) {
        int status = g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status();   // 0x0055022c
        flag = (status == 0);
        g_pEqSoundManager->Mp3Mgr->GetSort();   // 0x005500f1 (the result is dropped)
    }
    if (GetUIIniFilename()) {   // 0x00437481
        sprintf(buffer, (const char*)&g_0x005fc66c, (int)((char*)&LastM3U));  // 0x005c5f6c
        SaveToUIIniFile(((CXStr*)(((char*)&INIStorageName)))->operator char*(), (char*)((int)"LastM3U"), buffer); // 0x004374fa; 0x00577e80; 0x005fd6a4

        n = (flag == 0);
        sprintf(buffer, (const char*)"%d", n);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(((CXStr*)(((char*)&INIStorageName)))->operator char*(), (char*)((int)"Playing"), buffer); // 0x004374fa; 0x00577e80; 0x005fd69c

        sprintf(buffer, (const char*)"%d", n);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile(((CXStr*)(((char*)&INIStorageName)))->operator char*(), (char*)((int)"Random"), buffer); // 0x004374fa; 0x00577e80; 0x005fd694

        CSidlScreenWnd::StoreIniInfo();   // 0x0056fe10
    }
}
#pragma optimize("", on)
