// 0x10082d40 SharedString::SharedString(): the empty string. The constructor from a path with no path: every branch of it is dead, and
// the EH table (eqgame 0x005f1d98 has the same) keeps the dead code's states.
#include <string.h>   // strlen, strcpy (the real C runtime header; both expanded here)
#include "SharedString.h"

#pragma inline_depth(1)   // with more, the dead code gets more temporaries and the EH table's cleanup another slot
SharedString::SharedString()   // 0x10082d40
    : m_pfs(0)
{
    const char* path = 0;
    tag = 0;
    if (path) {
        unsigned int length = strlen(path);
        if (length) {
            m_pfs = SharedArray<char>(length + 1);   // 0x1002a710
            strcpy(&m_pfs[0], path);
            tag = 0;
        }
    }
}
