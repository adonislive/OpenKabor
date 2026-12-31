#include <string.h>
#include "Messages.h"

// 0x10030a80 -- copies the next size bytes. Mistake of the DLL: it doesn't look at the end of the message
void __cdecl unpack_bytes(void *to, int size)
{
    memcpy(to, unpack_data + unpack_offset, size);   // 0x10292de0, 0x10292de8
    unpack_offset += size;   // 0x10292de8
}
