#include "CXWnd.h"

// 0x0040231c CXWnd_GetTooltip
// thiscall, ECX=this, RET 4: the one stack argument is the hidden pointer to the returned CXStr
// Frame: PUSH EBP; MOV EBP,ESP; PUSH ECX; PUSH ECX (default /Os)
// AND [EBP-8],0; if ToolTipText's rep is non-null LOCK INC; copy it into the returned CXStr

#include "Interlocked.h"

#pragma optimize("y", off)


// 0x0040231c
CXStr CXWnd::GetTooltip() const   // ToolTipText by value (was int** IGR_0x40231c::g_0x0040231c(int** dest))
{
    return ToolTipText;
}
