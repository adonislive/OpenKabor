#include "CStmlWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x00584120 CStmlWnd::IsCharacterNotEquals (MMOBUGS static bool IsCharacterNotEquals(unsigned short); Mac IsCharacterNotEquals(wchar_t))
// -- a 12-byte leaf, __cdecl, no frame.
// Predicate callback passed by address from ParseSTML 0x005826a0 / ParseSTMLTable 0x00584540 /
// ParseSTMLTableAttributes 0x00585cf0; the scan terminator for an attribute NAME, which ends at '='.

bool CStmlWnd::IsCharacterNotEquals(unsigned short c)   // 0x00584120
{
    return c != 0x3d;
}
