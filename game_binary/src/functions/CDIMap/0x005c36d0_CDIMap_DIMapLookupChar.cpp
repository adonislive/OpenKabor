
// 0x005c36d0 CDIMap::DIMapLookupChar (Mac): a key's character, from table 0x0062c270
// when the first flag is set, 0x0080a1dc when the second is, else 0x0062c170; CEditWnd::HandleKeyboardMsg 0x005a3010 calls it

#pragma optimize("t", on)

extern "C" char g_0x0062c270[];  // table1
extern "C" char g_0x0080a1dc[];  // table2
extern "C" char g_0x0062c170[];  // table3

#include "CDIMap.h"
char CDIMap::DIMapLookupChar(unsigned int keyCode, bool bShift, bool bCtrl)   // 0x005c36d0
{
    if (bShift)
        return g_0x0062c270[keyCode];
    if (bCtrl)
        return g_0x0080a1dc[keyCode];
    return g_0x0062c170[keyCode];
}
