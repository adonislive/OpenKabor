
// 0x005586e7 VCmdNotifySink::AddRef, with Release folded on it (our earlier name returnTrue_stdcall1)
// __stdcall, 1 arg (this), returns 1; under /Os the 1 is loaded with push 1 / pop eax, not mov eax
// data close-out: VCmdNotifySink::AddRef and ::Release, slots 1 and 2 of vtable 0x005e8fb8 (both
// hold 0x005586e7; VCmdNotifySink.h) -- was the free g_0x005586e7(int), named by no other file; its one argument was
// `this`. Release is the same code: a compiler_generated.txt fold line with this file as producer.

#pragma optimize("s", on)

#include "VCmdNotifySink.h"

int __stdcall VCmdNotifySink::AddRef()   // 0x005586e7
{
    return 1;
}

int __stdcall VCmdNotifySink::Release()   // fold of 0x005586e7
{
    return 1;
}
