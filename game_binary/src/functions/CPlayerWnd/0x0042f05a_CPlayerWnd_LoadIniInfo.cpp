#include "CPlayerWnd.h"
// 0x0042f05a CPlayerWnd_LoadIniInfo
// /O1 default: EBP frame, this=ESI

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
extern "C" void __cdecl LoadStringFromUIIniFile(char*, const char*, char*, char*, int);   // 0x00437542
extern "C" char strings_False[];   // 0x005fb6e8
extern "C" char g_0x005fc66c[];

#include "CXStr.h"


void CPlayerWnd::LoadIniInfo()   // 0x0042f05a
{
    char buf1[256];
    char buf2[256];
    if (GetUIIniFilename()) {   // 0x00437481
        const char* str = ShowPetHP ? "true" : strings_False;   // 0x005fb6d0; 0x005fb6e8
        sprintf(buf1, g_0x005fc66c, str);
        LoadStringFromUIIniFile(INIStorageName.operator char*(), "Petbars", buf1, buf2, 256); // 0x00437542; 0x00577e80; 0x005fd224
        char c = buf2[0];
        ShowPetHP = (c == 't' || c == 'T' || c == '1');
        CSidlScreenWnd::LoadIniInfo();   // 0x0056f5a0 (virtual, called directly)
    }
}
