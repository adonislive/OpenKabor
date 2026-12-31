#include <string.h>  // memcmp (the real C runtime header)
extern const int g_0x005ebe28[]; // GUID 1 = IID_IUnknown (.rdata, const; was spelled as its first int)

// 0x00558605 VDctNotifySink::QueryInterface (our earlier name QueryInterfaceByGuid)

extern "C" int g_0x005e8158;  // GUID 2

struct IUnk_vtable {
    void* qi;
    void (__stdcall *AddRef)(void*);
};

struct IUnk_QI {
    IUnk_vtable* vtable;
};

#include "VDctNotifySink.h"
// 0x00558605
int __stdcall VDctNotifySink::QueryInterface(const void* guid, void** outPtr)   // 0x00558605 slot 0
{
    *((IUnk_QI**)outPtr) = 0;
    if (memcmp(guid, &g_0x005ebe28, 16) != 0 &&  // 0x005ca2f0
        memcmp(guid, &g_0x005e8158, 16) != 0)  // 0x005ca2f0
    {
        return (int)0x80004002;
    }
    *((IUnk_QI**)outPtr) = ((IUnk_QI*)this);
    ((IUnk_QI*)this)->vtable->AddRef(((IUnk_QI*)this));
    return 0;
}
