#include "EQMisc.h"

#include "CInvSlot.h"
// 0x00421b3e CInvSlot_CInvSlot -- on the header class
CInvSlot::CInvSlot()   // the compiler stores the vtable (0x005e59e0)
{
    Index = -1;
    InvSlotWnd = 0;
    TextureAnimation = 0;
}

// ============================================================
// Batch 8 ? CLEAN member init + tail jump functions
// ============================================================
