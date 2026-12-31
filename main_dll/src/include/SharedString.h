// SharedString.h -- the pack-file code's shared string. The same class as eqgfx's and eqgame's SharedString.h.
#ifndef SHAREDSTRING_H
#define SHAREDSTRING_H

#include "SharedArray.h"

// 0x1000ab30, expanded where the original expands it
template<>
inline SharedArray<char>::SharedT::SharedT(char* aT, int len)
    : array(aT), arrayLength(len)
{
}

struct SharedString {
    SharedString(const char* path);     // 0x10009fc0
    SharedString();                     // 0x100120b0
    SharedString& operator=(const SharedString& src);   // 0x1000a0a0
    int getStringLength() const;        // 0x1000a2b0  without the end byte; expanded only where a file defines it inline
    void _updateTag();                  // 0x10012080  works the tag out if it is 0
    SharedArray<char> m_pfs;            // +0x00  the characters and their end byte
    int tag;                            // +0x04  the CRC-32 of the characters and their end byte, or 0
};

#endif
