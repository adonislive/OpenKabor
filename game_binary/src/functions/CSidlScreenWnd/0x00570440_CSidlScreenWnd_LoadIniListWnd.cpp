#include "CListWnd.h"

// 0x00570440 CSidlScreenWnd_LoadIniListWnd
#pragma optimize("t", on)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
extern "C" int __cdecl LoadIntFromUIIniFile(char*, char*, int);   // 0x0043756d
#include "EQMisc.h"   // g_UseIniFile
extern "C" char g_0x0062a78c;

#include "CSidlScreenWnd.h"



void CSidlScreenWnd::LoadIniListWnd(CListWnd* listWnd, char* listName)   // 0x00570440
{
    char buf[256];
    if (!GetUIIniFilename()) return;   // 0x00437481
    if (!g_UseIniFile) return;   // 0x0062a78c
    if (!listWnd) return;
    if (!listName) return;
    if (!listWnd->ColumnsSizable) return;

    int count;
    if (listWnd->Columns.count < 1)
        count = 1;
    else
        count = listWnd->Columns.count;

    for (int i = 0; i < count; i++) {
        sprintf(buf, "%s_ColWidth_%d", listName, i);   // 0x0062a854
        int width = LoadIntFromUIIniFile(INIStorageName.operator char*(), buf, -1);   // 0x0043756d
        if (width != -1) {
            listWnd->SetColumnWidth(i, width); // 0x00579120
        }
    }
}
#pragma optimize("", on)
