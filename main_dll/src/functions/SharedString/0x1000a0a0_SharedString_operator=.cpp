#include "SharedString.h"

// 0x1000a0a0 -- the assignment: takes src's characters, shared and not copied, and its tag. The same code as eqgfx 0x1002a850 and eqgame 0x004d574a.
inline SharedString& SharedString::operator=(const SharedString& src)
{
    m_pfs = src.m_pfs;   // 0x1000aa80
    tag = src.tag;
    return *this;
}

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) SharedString& (SharedString::*g_writeOut_1000a0a0)(const SharedString&) = &SharedString::operator=;
