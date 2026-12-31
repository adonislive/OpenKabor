#include "Messages.h"

// 0x10030940 unpack_long (the Mac client's name) -- the next number of 4 bytes
unsigned int __cdecl unpack_long()
{
    unsigned int value = 0;
    if (unpack_offset + sizeof(value) <= 0x2000) {   // 0x10292de8
        value = *(unsigned int *)&unpack_data[unpack_offset];   // 0x10292de0, 0x10292de8
        unpack_offset += sizeof(value);   // 0x10292de8
    }
    return value;
}
