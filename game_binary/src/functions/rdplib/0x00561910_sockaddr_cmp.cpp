// 0x00561910 sockaddr_cmp
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
#pragma intrinsic(memcmp)

#pragma optimize("t", on)
// 0x00561910
int __cdecl sockaddr_cmp(void* key1, void* key2)
{
    unsigned short keyType = *(unsigned short*)key1;   // the address family: every address's first word
    if (keyType == *(unsigned short*)key2) {
        switch (keyType) {
        case 0x45:
            return memcmp(key1, key2, 4);
        case 6:
            return memcmp(key1, key2, 14);
        case 2:
            return memcmp(key1, key2, 8);
        }
    } else if (*(unsigned short*)key2 != keyType) {
        return (*(unsigned short*)key2 < keyType) ? 1 : -1;
    }
    return *(volatile int*)&key1;
}
#pragma optimize("", on)
