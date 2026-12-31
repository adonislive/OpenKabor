#include <string.h>
#include "Messages.h"

// 0x10030970 unpack_string (the Mac client's name) -- the next text; it stays until the next call
char * __cdecl unpack_string()
{
    int i = 0;
    while (unpack_offset + i < 0x2000 && unpack_data[unpack_offset + i] != 0) {   // 0x10292de8, 0x10292de0
        unpackedString[i] = unpack_data[unpack_offset + i];   // 0x1028ede0, 0x10292de0, 0x10292de8
        i++;
    }
    unpackedString[i] = 0;   // 0x1028ede0
    unpack_offset += strlen(unpackedString) + 1;   // 0x10292de8, 0x1028ede0
    return unpackedString;   // 0x1028ede0
}
