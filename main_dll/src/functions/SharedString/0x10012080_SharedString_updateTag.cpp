#include "SharedString.h"
#include "CRC32Generator.h"

// 0x10012080 SharedString::_updateTag (the PPC client's name) -- works the tag out if it is 0: the CRC-32 of the characters and their end byte. The
// maps of the packs and of their files find a name by it. The same code as eqgfx 0x10082d10 and eqgame 0x005656d0.
void SharedString::_updateTag()
{
    if (tag == 0 && m_pfs.shared) {
        unsigned int length = m_pfs.shared->arrayLength;
        const unsigned char* text = (const unsigned char*)m_pfs.shared->array;
        CRC32Generator crc;
        tag = crc.generateCRC32(text, length);   // 0x10011780
    }
}