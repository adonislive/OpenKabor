#include "Messages.h"

// 0x100307b0 pack_begin (the Mac client's name) -- starts a message with its number, SISAMSG_...
void __cdecl pack_begin(int code)
{
    *(short *)pack_data = code;   // 0x1028cde0
    pack_offset = 2;   // 0x10292de4
}
