
// 0x0055594d UdpLibrary::NextPrime (2003 hashtable.hpp; our earlier name FindNextPrime)
#include "HashTable.h"   // UdpLibrary::IsPrime / NextPrime (UDP)

// UdpLibrary::IsPrime 0x00555972 (HashTable.h)

namespace UdpLibrary {
// 0x0055594d
int NextPrime(int number)   // was extern "C" g_0x0055594d (UDP)
{
    if (number % 2 == 0)
        number++;
    while (!IsPrime(number))
        number += 2;
    return number;
}
}   // namespace UdpLibrary
