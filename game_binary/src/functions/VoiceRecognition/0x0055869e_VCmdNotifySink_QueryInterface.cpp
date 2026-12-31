#include <string.h>  // memcmp (the real C runtime header)
extern const int g_0x005ebe28[]; // GUID 1 = IID_IUnknown (.rdata, const; was spelled as its first int)

// 0x0055869e VCmdNotifySink::QueryInterface (our earlier name validateGuidAndSetFlag)
// data close-out: VCmdNotifySink::QueryInterface, slot 0 of vtable 0x005e8fb8 (VCmdNotifySink.h)
// was the free g_0x0055869e(int flagValue, ...), named by no other file; flagValue was `this` (stdcall: the first stack
// argument).

extern "C" int g_0x005e8058;  // GUID 2

#include "VCmdNotifySink.h"
int __stdcall VCmdNotifySink::QueryInterface(const void* guidToCheck, int* outFlagPtr)   // 0x0055869e
{
    *outFlagPtr = 0;
    if (memcmp(guidToCheck, &g_0x005ebe28, 16) != 0 &&  // 0x005ca2f0
        memcmp(guidToCheck, &g_0x005e8058, 16) != 0)  // 0x005ca2f0
    {
        return (int)0x80004002;
    }
    *outFlagPtr = (int)this;
    return 0;
}
