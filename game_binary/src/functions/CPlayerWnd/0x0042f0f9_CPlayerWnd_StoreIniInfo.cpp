#include "CPlayerWnd.h"
// 0x0042f0f9 CPlayerWnd_StoreIniInfo
// Uses EBP frame, this=ESI -> /O1 default (no pragma t)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa
extern "C" char strings_False[];   // 0x005fb6e8
extern "C" char g_0x005fc66c[];

#include "CXStr.h"


void CPlayerWnd::StoreIniInfo()   // 0x0042f0f9
{
    char buf[256];
    if (GetUIIniFilename()) {   // 0x00437481
        const char* str = ShowPetHP ? "true" : strings_False;   // 0x005fb6d0; 0x005fb6e8
        sprintf(buf, g_0x005fc66c, str);
        SaveToUIIniFile(INIStorageName.operator char*(), "Petbars", buf); // 0x004374fa; 0x00577e80; 0x005fd224
        CSidlScreenWnd::StoreIniInfo();   // 0x0056fe10 (virtual, called directly)
    }
}
