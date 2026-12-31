extern int g_0x00623588[];

// 0x00555972 UdpLibrary::IsPrime (Mac, 2003 hashtable.hpp)
// cdecl, 1 arg: int numberToCheck, returns bool (UCHAR)
// Iterates primes table at 0x623588..0x624528 (4 bytes per entry)
// Table size: (0x624528 - 0x623588) / 4 = 0xFA8 entries

#include "HashTable.h"   // UdpLibrary::IsPrime (UDP)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
namespace UdpLibrary {
// 0x00555972
bool IsPrime(int numberToCheck)   // was extern "C" g_0x00555972 (UDP)
{
    int* p = g_0x00623588;
    int* end = (int*)((char*)g_0x00623588 + (0x624528 - 0x623588));
    while (p < end) {
        int prime = *p;
        if (prime * prime >= numberToCheck)
            return 1;
        if (numberToCheck % prime == 0)
            return 0;
        p++;
    }
    return 1;
}
}   // namespace UdpLibrary
