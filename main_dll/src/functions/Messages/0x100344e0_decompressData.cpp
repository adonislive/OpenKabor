#include "Messages.h"
#include "Lzo.h"

// 0x100344e0 -- unpacks size bytes of LZO data. Returns true when that fails. The length of the result isn't used
int __cdecl decompressData(const char *from, unsigned short size, char *to)
{
    unsigned int length;                // of the result

    return lzo1x_decompress((const unsigned char *)from, size, (unsigned char *)to, &length, 0) != 0;
}
