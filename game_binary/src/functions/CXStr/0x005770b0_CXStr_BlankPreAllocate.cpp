// 0x005770b0 CXStr::BlankPreAllocate (Mac / PPC BlankPreAllocate(int))
#pragma optimize("t", on)
#include "CXStr.h"
void CXStr::BlankPreAllocate(int minCapacity) {   // 0x005770b0
    if (minCapacity >= 0) {
        Assure(minCapacity + 1, 0);
    }
}
#pragma optimize("", on)
