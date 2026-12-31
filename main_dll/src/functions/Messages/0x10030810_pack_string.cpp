#include <string.h>
#include "Messages.h"

// 0x10030810 pack_string (the Mac client's name) -- adds a text and the 0 at its end. Mistake of the DLL: for an empty text it doesn't check the room
// that is left
void __cdecl pack_string(const char *text)
{
    int length = strlen(text);
    if (length == 0) {
        pack_data[pack_offset] = 0;   // 0x1028cde0, 0x10292de4
        pack_offset++;   // 0x10292de4
    }
    else if (pack_offset + length + 1 <= 0x2000) {   // 0x10292de4
        char *to = &pack_data[pack_offset];   // 0x1028cde0, 0x10292de4
        while ((*to++ = *text++) != 0)   // strcpy gives other bytes
            ;
        pack_offset += length + 1;   // 0x10292de4
    }
}
