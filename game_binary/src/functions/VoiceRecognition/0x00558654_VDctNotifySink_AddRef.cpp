
// 0x00558654 VDctNotifySink::AddRef (our earlier name IRefCounted_AddRef)
#include "VDctNotifySink.h"
// 0x00558654
int __stdcall VDctNotifySink::AddRef()   // slot 1, 0x00558654
{
    return ++refCount;   // +0x04
}
