#include "CListWnd.h"
// 0x00570500 CSidlScreenWnd_StoreIniListWnd
// /Ot: this=EBX (4th reg), EBP=listWnd, EDI=count, ESI=i
#pragma optimize("t", on)

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int __cdecl sprintf(char*, const char*, ...);
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa
#include "EQMisc.h"   // g_UseIniFile
extern "C" char g_0x0062a78c;

#include "CSidlScreenWnd.h"



void CSidlScreenWnd::StoreIniListWnd(const CListWnd* listWnd, char* listName)   // 0x00570500
{
    char buf1[256];
    char buf2[256];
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
        sprintf(buf1, "%s_ColWidth_%d", listName, i);   // 0x0062a854
        int width = ((CListWnd*)listWnd)->GetColumnWidth(i); // 0x00579090 (not const in CListWnd.h, so the const list is cast back)
        sprintf(buf2, "%d", width);   // 0x005fb348
        SaveToUIIniFile(INIStorageName.operator char*(), buf1, buf2);   // 0x004374fa
    }
}
#pragma optimize("", on)
