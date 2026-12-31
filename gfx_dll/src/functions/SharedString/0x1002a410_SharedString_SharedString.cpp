// 0x1002a410 SharedString::SharedString(const char*): a copy of a text; NULL and "" both give the empty string, which has no array. The tag is 0:
// not worked out yet. The same function as eqgame 0x004d56df.
#include <string.h>   // strlen, strcpy (the real C runtime header; both expanded here)
#include "SharedString.h"

inline SharedString::SharedString(const char* path)   // 0x1002a410
    : m_pfs(0)
{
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

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_SharedString_SharedString(SharedString* object, const char* path)
{
    object->SharedString::SharedString(path);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_SharedString_SharedString)(SharedString*, const char*) = writeOut_SharedString_SharedString;
