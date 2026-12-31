// The same code as eqgame 0x00567bd0 (functions/SharedPointer/0x00567bd0_SharedPointer_updateSharedPointer.cpp).
// 0x10085100 Share<StdFileMap>::operator=: lets the map of files it had go and shares other's from now on; the same steps as
// Share<PackFile>::operator= 0x1002a7b0.
#include "Share.h"

template<>
Share<StdFileMap>& Share<StdFileMap>::operator=(Share<StdFileMap> other)   // 0x10085100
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
