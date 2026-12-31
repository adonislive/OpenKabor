#include "Messages.h"

// 0x10030910 -- the next number of 2 bytes
unsigned short __cdecl unpack_word()
{
    unsigned short value = 0;
    if (unpack_offset + sizeof(value) <= 0x2000) {   // 0x10292de8
        value = *(unsigned short *)&unpack_data[unpack_offset];   // 0x10292de0, 0x10292de8
        unpack_offset += sizeof(value);   // 0x10292de8
    }
    return value;
}
