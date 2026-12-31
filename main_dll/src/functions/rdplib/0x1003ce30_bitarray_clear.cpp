#include "rdplib.h"

// 0x1003ce30 bitarray_clear (the Mac client's name) -- sets all bits to 0
void __cdecl bitarray_clear(bitarray_t* bitarray)
{
    memset(bitarray->bits, 0, sizeof(bitarray->bits));
    bitarray->high_byte = 0;
}
