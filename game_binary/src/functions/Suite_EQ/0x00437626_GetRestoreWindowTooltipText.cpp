#include "CXStr.h"

#include "StringTable.h"

// 0x00437626 GetRestoreWindowTooltipText -- returns a CXStr by value (the caller's slot is the hidden return pointer)
// Mac (__Z27GetRestoreWindowTooltipTextv) and PPC (GetRestoreWindowTooltipText__Fv); ours: GetNoHelpTextString. It
// returns the string-table text STR_RESTORE_THIS_WINDOW, the restore button's tooltip.
// Caller: CXWndManager::DrawWindows 0x0059e000. One of the Suite_EQ module's free functions.
#pragma optimize("gtsyp", off)
#pragma optimize("gs", on)
extern "C" CXStr __cdecl GetRestoreWindowTooltipText()   // 0x00437626
{
    int x = 0;   // the original keeps this zeroed local; OPEN: the `&x - &x` null below is a trick that keeps it (no natural form found yet)
    return CXStr(g_pStringTable->getString(STR_RESTORE_THIS_WINDOW, (bool*)((int)((char*)&x - (char*)&x)))); // 0x007f9490; 0x00550efe ; 0x00575f30
}
#pragma optimize("", on)
