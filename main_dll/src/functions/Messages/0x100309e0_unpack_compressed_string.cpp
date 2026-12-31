#include <string.h>
#include "Messages.h"

// 0x100309e0 -- the next text, which may be compressed: its compressed length comes first, 0 when it isn't compressed. The text stays until the next
// call. Mistakes of the DLL: after a compressed text the reading goes on at the wrong place, by the length of the unpacked text (no harm, because its
// only caller reads nothing after it); and a server's text that unpacks to more than 0x2000 bytes runs over uncompressedString
char * __cdecl unpack_compressed_string()
{
    unsigned short length = unpack_word();
    if (length > 0) {
        decompressData(unpack_data + unpack_offset, length, uncompressedString);   // 0x10292de0, 0x10292de8, 0x10290de0
        unsigned short unpackedLength = strlen(uncompressedString);   // 0x10290de0; the bytes need short
        unpack_offset += unpackedLength + 1;   // 0x10292de8
    }
    else {
        int i = 0;
        for (int position = unpack_offset; position < 0x2000 && unpack_data[position] != 0; i++, position++)   // 0x10292de8, 0x10292de0
            uncompressedString[i] = unpack_data[position];   // 0x10290de0, 0x10292de0
        uncompressedString[i] = 0;   // 0x10290de0
        unpack_offset += i + 1;   // 0x10292de8
    }
    return uncompressedString;   // 0x10290de0
}
