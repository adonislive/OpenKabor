#include "rdplib.h"

// 0x1003a650 sockaddr_cmp (the Mac client's name) -- compares two addresses, their family first: below 0, 0 or above 0. Mistake of the DLL: for two IPX
// addresses it returns a value that is never set, because only AF_INET and the serial line are compared
int __cdecl sockaddr_cmp(void* first_key, void* second_key)
{
    int result;
    unsigned short keyType = *(unsigned short*)first_key;   // the address family: every address's first word
    if (keyType == *(unsigned short*)second_key) {
        switch (keyType) {
        case AF_COMPORT:   // a serial line
            result = memcmp(first_key, second_key, 4);   // family and port
            break;
        case AF_INET:
            result = memcmp(first_key, second_key, 8);   // family, port and address
            break;
        }
    } else {
        result = (*(unsigned short*)second_key < keyType) ? 1 : -1;
    }
    return result;
}