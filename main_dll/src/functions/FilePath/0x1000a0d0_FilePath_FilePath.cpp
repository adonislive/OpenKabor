#include <string.h>   // strlen, strcpy (the real C runtime header; both expanded here)
#include "FilePath.h"

// The two functions that the original expands here: the first as in its own file 0x10009fc0, the second not quite as in its own, 0x1000a2f0.
inline SharedString::SharedString(const char* path)
    : m_pfs(0)                                       // 0x1000a9f0
{
    tag = 0;
    if (path) {
        unsigned int length = strlen(path);
        if (length) {
            m_pfs = SharedArray<char>(length + 1);   // 0x1000aa80, 0x1000a9f0
            strcpy(&m_pfs[0], path);
            tag = 0;
        }
    }
}

// The characters are read from the array each time: with one variable for them the compiler also expands ~SharedArray at 0x1000a255,
// which the DLL calls. The variable lowered is needed too.
inline FilePath::FilePath(const SharedString& source)   // 0x1000a2f0
    : SharedString(0)
{
    SharedArray<char> buffer(source.getStringLength() + 1);
    int destIndex = 0;
    int length = source.getStringLength();
    bool separator = false;
    for (int i = 0; i < length; i++) {
        if (source.m_pfs.shared->array[i] >= 'A' && source.m_pfs.shared->array[i] <= 'Z') {
            buffer[destIndex++] = source.m_pfs.shared->array[i] + ' ';   // 0x20 more: the small letter
            separator = false;
        } else if (source.m_pfs.shared->array[i] != '\\' && source.m_pfs.shared->array[i] != '/') {
            buffer[destIndex++] = source.m_pfs.shared->array[i];
            separator = false;
        } else if (!separator) {
            buffer[destIndex++] = '/';
            separator = true;
        }
    }
    buffer[destIndex] = 0;
    SharedString lowered(&buffer[0]);
    SharedString::operator=(lowered);
}

// 0x1000a0d0 -- the constructor from a const char*: the inline one of FilePath.h, written out. The same function as eqgame 0x004d5659.
// The pointer makes the compiler write the constructor out; the linker drops the pointer. The compiler works on this helper first, and
// that matters: the setting for addressing through esp stays on from the function before, and with it the two equal ends of the loop's
// branches count as 21 bytes, enough to be merged (0x1000a1d5).
#pragma inline_depth(0)
inline void writeOut_1000a0d0(FilePath* object, const char* path)
{
    object->FilePath::FilePath(path);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_1000a0d0)(FilePath*, const char*) = writeOut_1000a0d0;
