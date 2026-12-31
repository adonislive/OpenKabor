#include "Messages.h"

// 0x100308c0 unpack_begin (the Mac client's name) -- starts reading a message, after its number
void __cdecl unpack_begin(void *message)
{
    unpack_data = (char *)message;   // 0x10292de0
    unpack_offset = 2;   // 0x10292de8
}
