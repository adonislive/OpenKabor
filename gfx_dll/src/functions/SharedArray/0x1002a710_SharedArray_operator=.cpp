// 0x1002a710 SharedArray<char>::operator=: lets the array it had go and shares other's from now on; the characters are not copied. `other` is a
// copy made for the call, so the test for itself never comes true. The same function as eqgame 0x004d6ac6.
#include "SharedArray.h"

template<>
SharedArray<char>& SharedArray<char>::operator=(SharedArray<char> other)   // 0x1002a710
{
    if (&other == this)
        return *this;
    if (shared)
        shared->decrementReferenceCount();
    shared = other.shared;
    if (other.shared)
        ++other.shared->refCount;
    return *this;
}
