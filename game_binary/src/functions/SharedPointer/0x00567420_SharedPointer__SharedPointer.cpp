// COMPILE_FLAGS: /O1 /GR
extern int g_0x00809968;
struct Node_TM;
struct TreeManager_tm { Node_TM** clearTreeNodes(Node_TM** result, Node_TM* startNode, Node_TM* endNode); };   // 0x005674f0; definer's declaration (?clearTreeNodes@TreeManager_tm@@QAEPAPAUNode_TM@@PAPAU2@PAU2@1@Z)
// 0x00567420 SharedPointer_~SharedPointer
// Source shape: explicit pre+post temps for d->field4
// For calls of form func(&local, *ptr, ptr) under /Ot, declaring an
// explicit `int firstVal = *ptr;` BEFORE the call forces the c2.dll scheduler
// to keep ptr in EAX across PUSH, deref into ECX, then LEA into EAX — matching
// the canonical scheduling order. Without this temp, the scheduler hoists LEA
// before PUSH (latency fill), producing same-size but different-register code.
// Also: declaring `int* fld2 = d->field4;` for a POST-call reload influences
// the register allocator to pick EAX (matching) instead of ECX/EDX (mismatch).

// was (in the extern "C" block below): void __cdecl g_0x005c63b3(void* p);  -> ::operator delete (0x005c63b3 ??3@YAXPAX@Z)
void __cdecl operator delete(void *) throw();   // 0x005c63b3 ??3@YAXPAX@Z -- as VC6 <new> declares it (_THROW0()): not a throw point, as the original
extern "C" {
    extern void* g_0x0080996c;   // defined in HashMap_data.cpp
}

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;   // the local lock stand-in below, on the real class

struct InnerNode {
    int field0;
    int* field4;
    int field8;
    int fieldC;
    void clearTreeNodes(void* buf, int v, int* p);   // 0x005674f0
};

// (placement): the base is the header class ShareBase (vtable 0x005e97a8; its pure virtual dtor's out-of-line copy 0x004d6abb, which the original's unwind calls), included before the "t" pragma so the copies it makes keep the /O1 forms
// the class is the header's SharedPointer (vtable 0x005e97b0), now on that base with the +0x08
// member (was the local stand-in SP : ShareBase, whose own vtable ??_7SP the dtor stored)
#include "Share.h"   // includes ShareBase.h -- before the "t" pragma, as above (eqgame RTTI Share<std::map<...>>::SharedT)

#pragma optimize("t", on)

// 0x00567420 SharedPointer_~SharedPointer
template<>
Share<std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> > >::SharedT::~SharedT() {   // 0x00567420 (before that SP::~SP)
    InnerNode* d = (InnerNode*)field_08;
    if (d) {
        int firstVal = *(int*)d->field4;
        int tempBuf;
        ((TreeManager_tm*)(d))->clearTreeNodes((Node_TM** )(&tempBuf), (Node_TM*)(firstVal), (Node_TM*)(d->field4));   // 0x005674f0
        int* fld2 = d->field4;
        ::operator delete((void*)fld2);  // 0x005c63b3
        d->field4 = 0;
        d->fieldC = 0;
        {
            FCLock lock;
            if (--g_0x00809968 == 0) {
                ::operator delete(g_0x0080996c);  // 0x005c63b3
                g_0x0080996c = 0;
            }
        }
        ::operator delete((void*)d);  // 0x005c63b3
    }
}
