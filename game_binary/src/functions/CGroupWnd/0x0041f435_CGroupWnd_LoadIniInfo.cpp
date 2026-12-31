#include "CGroupWnd.h"
// 0x0041f435 CGroupWnd_LoadIniInfo
// /O1 default: EBP frame, this=ESI
// Twin: 0x0042f05a CPlayerWnd_LoadIniInfo (field_144 -> field_164)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
extern "C" void __cdecl LoadStringFromUIIniFile(char*, const char*, char*, char*, int);   // 0x00437542
extern "C" char strings_False[];   // 0x005fb6e8
extern "C" char g_0x005fc66c[];

#include "CXStr.h"


void CGroupWnd::LoadIniInfo()   // 0x0041f435
{
    char buf1[256];
    char buf2[256];
    if (GetUIIniFilename()) {   // 0x00437481
        const char* str = ShowPets ? "true" : strings_False;   // 0x005fb6d0; 0x005fb6e8
        sprintf(buf1, g_0x005fc66c, str);
        LoadStringFromUIIniFile(INIStorageName.operator char*(), "Petbars", buf1, buf2, 256); // 0x00437542; 0x00577e80; 0x005fd224
        char c = buf2[0];
        ShowPets = (c == 't' || c == 'T' || c == '1');
        CSidlScreenWnd::LoadIniInfo();   // 0x0056f5a0 (virtual, called directly)
    }
}
