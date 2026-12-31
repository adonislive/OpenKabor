#include "Messages.h"

// 0x100308e0 -- the next byte. After 0x2000 bytes this function and the others that read return 0; they don't know how long the message really is
char __cdecl unpack_byte()
{
    char value = 0;
    if (unpack_offset + 1 <= 0x2000) {   // 0x10292de8
        value = unpack_data[unpack_offset];   // 0x10292de0, 0x10292de8
        unpack_offset++;   // 0x10292de8
    }
    return value;
}
