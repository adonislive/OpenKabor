#include <string.h>   // strlen, strcpy (the real C runtime header; both expanded here)
#include "FilePath.h"

// The three SharedString members that the original expands here, written as in their own files 0x1000a2b0, 0x10009fc0 and 0x1000a0a0.
inline int SharedString::getStringLength() const
{
    if (m_pfs.getStringLength() > 0) return m_pfs.getStringLength() - 1;   // 0x1000ab20
    return 0;
}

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

inline SharedString& SharedString::operator=(const SharedString& src)
{
    m_pfs = src.m_pfs;                               // 0x1000aa80
    tag = src.tag;
    return *this;
}

// 0x1000a2f0 -- the constructor from a SharedString: copies a path with a to z in place of A to Z and one / for each run of \ and /, so that
// different spellings of a path come out the same. The same function as eqgfx 0x1002a8a0 and eqgame 0x004d5787; eqmain calls more of its members.
FilePath::FilePath(const SharedString& source)
    : SharedString(0)
{
    SharedArray<char> buffer(source.getStringLength() + 1);
    int destIndex = 0;
    int length = source.getStringLength();
    bool separator = false;
    for (int i = 0; i < length; i++) {
        char c = source.m_pfs[i];
        if (c >= 'A' && c <= 'Z') {
            buffer[destIndex++] = c + ' ';   // 0x20 more: the small letter
            separator = false;
        } else if (c != '\\' && c != '/') {
            buffer[destIndex++] = c;
            separator = false;
        } else if (!separator) {
            buffer[destIndex++] = '/';
            separator = true;
        }
    }
    buffer[destIndex] = 0;
    SharedString::operator=(SharedString(&buffer[0]));
}
