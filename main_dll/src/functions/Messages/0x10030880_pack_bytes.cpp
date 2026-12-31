#include <string.h>
#include "Messages.h"

// 0x10030880 -- adds size bytes as they are
void __cdecl pack_bytes(const void *data, int size)
{
    if (pack_offset + size <= 0x2000) {   // 0x10292de4
        memcpy(&pack_data[pack_offset], data, size);   // 0x1028cde0, 0x10292de4
        pack_offset += size;   // 0x10292de4
    }
}
