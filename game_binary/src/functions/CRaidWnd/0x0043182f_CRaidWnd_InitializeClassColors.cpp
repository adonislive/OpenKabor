// 0x0043182f CRaidWnd_InitializeClassColors
// Mac (__ZN8CRaidWnd21InitializeClassColorsEv), PPC (InitializeClassColors__8CRaidWndFv) and MMOBUGS's list
// (EQClasses.h:3875, EQClasses.cpp:2537); ours: LoadClassColors. The twin of CRaidOptionsWnd::InitializeClassColors
// 0x0042fba2: it reads the 15 ClassColor%d keys of the ini's RaidWindow section into ClassColors (LoadStringFromUIIniFile
// 0x00437542), writing -1 where a key is missing (SaveToUIIniFile 0x004374fa). Caller: the constructor 0x0042fc89.
extern "C" int sprintf(char*, const char*, ...);
extern "C" int atoi(const char*);
extern "C" char* itoa(int, char*, int);
extern "C" void __cdecl LoadStringFromUIIniFile(const char* section, const char* key, const char* defaultVal, char* output, int size);   // the definer's name (0x00437542_LoadStringFromUIIniFile.cpp)
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa
#include "CRaidWnd.h"
void CRaidWnd::InitializeClassColors()   // 0x0043182f
{
    char szKey[128];
    char szValue[128];
    char szBuf[128];
    int i;
    if ((int)SidlPiece != 0) {
        for (i = 0; i < 15; i++) {
            sprintf(szKey, "ClassColor%d", i);
            LoadStringFromUIIniFile("RaidWindow", szKey, "*NULL*", szValue, 0x80);   // 0x00437542
            if (szValue[0] == '*') {
                itoa(-1, szBuf, 10);
                SaveToUIIniFile("RaidWindow", szKey, szBuf);   // 0x004374fa
 // SaveToUIIniFile
                ClassColors[i] = -1;
            } else {
                ClassColors[i] = atoi(szValue);
            }
        }
    }
}
