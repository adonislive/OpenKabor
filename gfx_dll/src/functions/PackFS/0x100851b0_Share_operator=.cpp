// The same code as eqgame 0x00567cc0 (functions/SharedPointer/0x00567cc0_updateReferenceCount.cpp).
// 0x100851b0 Share<_PackFSData>::operator=: lets the pack file it had go and shares other's from now on; the same steps as
// Share<PackFile>::operator= 0x1002a7b0.
#include "Share.h"

template<>
Share<_PackFSData>& Share<_PackFSData>::operator=(Share<_PackFSData> other)   // 0x100851b0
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
