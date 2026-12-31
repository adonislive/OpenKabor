#include <string.h>   // strlen, strcpy
#include "SharedString.h"

// 0x100120b0 -- the constructor without a text: the empty string. As in eqgfx 0x10082d40 and eqgame 0x00565700 it is the constructor from a path,
// with no path: every branch is dead and only the two zero stores are left.
SharedString::SharedString()
    : m_pfs(0)
{
    const char* path = 0;
    tag = 0;
    if (path) {
        unsigned int length = strlen(path);
        if (length) {
            m_pfs = SharedArray<char>(length + 1);   // 0x1000aa80
            strcpy(&m_pfs[0], path);
            tag = 0;
        }
    }
}
