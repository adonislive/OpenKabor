#include "CXStr.h"

#include "StringTable.h"

// 0x004375fe GetMinimizeWindowTooltipText -- returns a CXStr by value (the caller's slot is the hidden return pointer)
// Mac (__Z28GetMinimizeWindowTooltipTextv) and PPC (GetMinimizeWindowTooltipText__Fv); ours: GetHelpTextFromStringTable.
// It returns the string-table text STR_MINIMIZE_THIS_WINDOW, the minimize button's tooltip.
// Caller: CXWndManager::DrawWindows 0x0059e000. One of the Suite_EQ module's free functions.
#pragma optimize("gtsyp", off)
#pragma optimize("gs", on)
extern "C" CXStr __cdecl GetMinimizeWindowTooltipText()   // 0x004375fe
{
    int x = 0;   // the original keeps this zeroed local; OPEN: the `&x - &x` null below is a trick that keeps it (no natural form found yet)
    return CXStr(g_pStringTable->getString(STR_MINIMIZE_THIS_WINDOW, (bool*)((int)((char*)&x - (char*)&x)))); // 0x007f9490; 0x00550efe ; 0x00575f30
}
#pragma optimize("", on)
