#include "Messages.h"

// 0x100307d0 -- adds a byte. What doesn't fit into the 0x2000 bytes of a message is left out, here and in the other functions that add something
void __cdecl pack_byte(char value)
{
    if (pack_offset + 1 <= 0x2000) {   // 0x10292de4
        pack_data[pack_offset] = value;   // 0x1028cde0, 0x10292de4
        pack_offset++;   // 0x10292de4
    }
}
