// 0x1002a850 SharedString::operator=: takes src's characters, shared and not copied, and its tag. The same function as eqgame 0x004d574a.
#include "SharedString.h"

inline SharedString& SharedString::operator=(const SharedString& src)   // 0x1002a850
{
    m_pfs = src.m_pfs;   // 0x1002a710
    tag = src.tag;
    return *this;
}

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) SharedString& (SharedString::*g_writeOut_SharedString_operator)(const SharedString&) = &SharedString::operator=;
