#include "Messages.h"

// 0x100307f0 pack_long (the Mac client's name) -- adds a number, 4 bytes
void __cdecl pack_long(int value)
{
    if (pack_offset + sizeof(value) <= 0x2000) {   // 0x10292de4
        *(int *)&pack_data[pack_offset] = value;   // 0x1028cde0, 0x10292de4
        pack_offset += sizeof(value);   // 0x10292de4
    }
}
