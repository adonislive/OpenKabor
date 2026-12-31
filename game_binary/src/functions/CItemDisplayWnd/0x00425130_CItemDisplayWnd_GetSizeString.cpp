#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x005fd3dc[];
extern int g_0x005fd3ec; // best guess: null_00000C3Ch_005fd3ec

// 0x00425130 CItemDisplayWnd_GetSizeString
// MMOBUGS's list (EQClasses.h:2536, the same signature); Mac and PPC don't have it; ours: GetItemSizeDescription. It copies
// the size word for size 0-3 (string ids g_0x005fd3dc), else the fallback string (g_0x005fd3ec), into the buffer.
// Caller: SetItem 0x00423640.



#include "StringTable.h"

#include "CItemDisplayWnd.h"
void CItemDisplayWnd::GetSizeString(int itemSize, char* outBuf)   // 0x00425130
{
    char* str;
    if (itemSize > 3 || itemSize < 0)
        str = g_pStringTable->getString(g_0x005fd3ec, 0); // 0x007f9490; 0x00550efe
    else
        str = g_pStringTable->getString(g_0x005fd3dc[itemSize], 0); // 0x007f9490; 0x00550efe
    strcpy(outBuf, str);  // 0x005c63c0
}
