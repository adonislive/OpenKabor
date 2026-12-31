
// 0x004cd7dd EQ_Container_IsOpen
// Reattributed from a DUPLICATE "CLootWnd_RequestLootSlot" label.
// The real CLootWnd::RequestLootSlot is 0x00426b02 (in the CLootWnd code block).
// This 11-byte non-virtual __thiscall getter reads isOpen@+0x10E (EQ_Container's
// open flag, set to 1 by Open @0x004cd7ad and tested ==1 by Close @0x004cd7c5)
// and returns (isOpen == 1). It sits between Close (0x004cd7c5) and
// EQ_Equipment::ctor (0x004cd7e8), inside EQ_Container's TU code block; in no
// vtable; all callers are container/inventory code (e.g.
// CContainerMgr::GetFreeContainerWnd @0x00416345 -> container->IsOpen()).
// Disasm: cmp byte ptr [ecx+0x10e], 1 ; sete al ; ret
#include "EQ_Container.h"

unsigned char EQ_Container::IsOpen() {   // 0x004cd7dd
    unsigned char r = (isOpen == 1);
    return r;
}
