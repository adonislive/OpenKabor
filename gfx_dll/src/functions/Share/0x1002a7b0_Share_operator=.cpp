// 0x1002a7b0 Share<PackFile>::operator=: lets the pack file it had go and shares other's from now on. `other` is a copy made for the call, so
// the test for itself never comes true; assigning a Share to itself does no harm all the same.
#include "Share.h"
#include "PackFile.h"

template<>
Share<PackFile>& Share<PackFile>::operator=(Share<PackFile> other)   // 0x1002a7b0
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
