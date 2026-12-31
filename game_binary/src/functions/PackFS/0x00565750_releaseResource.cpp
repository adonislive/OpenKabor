#include <io.h>  // _close (the real C runtime header)
struct Holder_565790 { void decrementReferenceCount(); };   // 0x00565790; definer's declaration (?decrementReferenceCount@Holder_565790@@QAEXXZ)
// 0x00565750 releaseResource
// Source shape: pragma optimize t — original uses ADD ESP,4 + MOV [mem],0 (not size-optimal)

#pragma optimize("t", on)


struct ResNode_b {
    int field0;
    int field4;
    void decrementReferenceCount();   // 0x00565790
};

struct Resource_b {
    ResNode_b* ptr;
    void releaseResource();   // 0x00565750
};

void Resource_b::releaseResource()   // 0x00565750
{
    ResNode_b* p = ptr;
    if (p) {
        _close(p->field4);  // 0x005caec6
        p = ptr;
        if (p) {
            ((Holder_565790*)(p))->decrementReferenceCount();   // 0x00565790
            ::operator delete(p);  // 0x005c63b3
        }
        ptr = 0;
    }
}
