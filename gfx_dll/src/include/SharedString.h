// SharedString.h -- the pack-file code's shared string. The same class as eqgame's SharedString.h.
#ifndef SHAREDSTRING_H
#define SHAREDSTRING_H

#include "SharedArray.h"

// 0x1002abe0, expanded where the original expands it
template<>
inline SharedArray<char>::SharedT::SharedT(char* aT, int len)
    : array(aT), arrayLength(len)
{
}

struct SharedString {
    SharedString(const char* path);     // 0x1002a410
    SharedString();                     // 0x10082d40
    SharedString(const SharedString& other);            // 0x1002a880
    SharedString& operator=(const SharedString& src);   // 0x1002a850
    int getStringLength() const         // without the end byte
    {
        return m_pfs.getStringLength() > 0 ? m_pfs.getStringLength() - 1 : 0;   // 0x1002abd0
    }
    SharedArray<char> m_pfs;            // +0x00  the characters and their end byte
    int tag;                            // +0x04  the CRC-32 of the characters and their end byte, or 0 (PPC: _updateTag)
    void _updateTag();                  // 0x10082d10  works the tag out if it is 0
};

#endif
