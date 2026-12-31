
// 0x005701e0 CSidlScreenWnd_StoreIniVis
#pragma optimize("t", on)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa


#include "CSidlScreenWnd.h"

void CSidlScreenWnd::StoreIniVis()   // 0x005701e0
{
    char buf[256];
    GetUIIniFilename();   // 0x00437481
    if (EnableINIStorage & 0x100) {
        int vis = IsVisible != 0;
        sprintf(buf, "%d", vis);   // 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), "Show", buf);  // 0x004374fa; 0x0062a834
        IniVisible = (IsVisible != 0);
    }
}
#pragma optimize("", on)
