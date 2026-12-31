#include "VDctNotifySink.h"

// 0x00558661 VDctNotifySink::Release (our earlier name decrementReferenceCount)


// 0x00558661
int __stdcall VDctNotifySink::Release()   // slot 2, 0x00558661
{
    refCount--;
    int result = refCount;
    if (result == 0 && this != 0) {
        this->~VDctNotifySink();   // 0x005585fe (was ((Util*)obj)->setVirtualTablePointer())
        ::operator delete(this);   // 0x005c63b3
    }
    return result;
}
