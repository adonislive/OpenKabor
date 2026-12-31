// 0x1002a670 Share<PackFile>::SharedT::~SharedT: destroys the pack file it holds; that comes when the last user has let go.
// 0x1002a650 is this file's compiler-made deleting destructor. The vtable 0x100c740c has no type record: this source
// file of the original was compiled without /GR.
#include "Share.h"
#include "PackFile.h"

template<>
Share<PackFile>::SharedT::~SharedT()   // 0x1002a670
{
    delete object;   // 0x10082d80
}
