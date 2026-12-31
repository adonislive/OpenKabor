// The same code as eqgame 0x005656d0 (functions/PackFS/0x005656d0_initializeStringIfEmpty.cpp).
// 0x10082d10 SharedString::_updateTag: works out the tag, the CRC-32 of the characters and their end byte, if
// it is 0. The PPC client's SharedString::_updateTag takes the same steps.
#include "SharedString.h"

class CRC32Generator {   // the class of 0x10085740
public:
    int generateCRC32(const unsigned char* data, unsigned int len) const;   // 0x10085740
};

void SharedString::_updateTag()   // 0x10082d10
{
    int val = tag;
    if (val != 0) return;
    SharedArray<char>::SharedT* p = m_pfs.shared;
    if (p == 0) return;
    int b = p->arrayLength;
    char* a = p->array;
    CRC32Generator local;
    tag = local.generateCRC32((const unsigned char*)a, b);   // 0x10085740
}
