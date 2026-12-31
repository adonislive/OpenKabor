#include "CMusicPlayerWnd.h"
// 0x00429132 CMusicPlayerWnd_LoadIniInfo  __thiscall
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int  sprintf(char* buf, const char* fmt, ...);                    // 0x005c5f6c
extern "C" int  LoadStringFromUIIniFile(char* fn, void* key, char* sec, char* out, int n); // 0x00437542 -- the definer's name (0x00437542_LoadStringFromUIIniFile.cpp)
extern "C" char* strcpy(char* d, const char* s);                             // 0x005c63c0

extern "C" char g_0x005fc66c[];   // format string (NAME_FORMAT)
extern "C" int  g_0x005fba28;

#include "CXStr.h"


// 0x00429132 CMusicPlayerWnd_LoadIniInfo
void CMusicPlayerWnd::LoadIniInfo()   // 0x00429132
{
    char defaultValue[256];
    char iniValue[256];

    if (GetUIIniFilename()) {   // 0x00437481
 // GetUIIniFilename
        sprintf(defaultValue, g_0x005fc66c, "***");   // 0x005fd680
        LoadStringFromUIIniFile(INIStorageName.operator char*(), "LastM3U", defaultValue, iniValue, 0x1ff);   // 0x00437542; 0x005fd6a4
        strcpy(LastM3U, iniValue);

        sprintf(defaultValue, g_0x005fc66c, &g_0x005fba28);
        LoadStringFromUIIniFile(INIStorageName.operator char*(), "Playing", defaultValue, iniValue, 0x1ff);   // 0x00437542; 0x005fd69c
        Playing = (iniValue[0] == '1' || iniValue[0] == 't' || iniValue[0] == 'T');

        sprintf(defaultValue, g_0x005fc66c, &g_0x005fba28);
        LoadStringFromUIIniFile(INIStorageName.operator char*(), "Random", defaultValue, iniValue, 0x1ff);   // 0x00437542; 0x005fd694
        Random = (iniValue[0] == '1' || iniValue[0] == 't' || iniValue[0] == 'T');

        CSidlScreenWnd::LoadIniInfo();   // 0x0056f5a0
    }
}
