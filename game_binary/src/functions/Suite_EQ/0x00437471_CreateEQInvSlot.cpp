#include "CSkillsSelectWnd.h"
#include "CInvSlotMgr.h"

// 0x00437471 CreateEQInvSlot
// Mac (__Z15CreateEQInvSlotP11CInvSlotWnd) and PPC (CreateEQInvSlot__FP11CInvSlotWnd); ours:
// CInvSlotMgr_CreateInventorySlot. It has g_pInvSlotMgr create the slot (CInvSlotMgr::CreateInvSlot 0x00422f42) for
// the inventory slot window that calls it. Caller: CInvSlotWnd::CInvSlotWnd 0x005a75e0. One of the Suite_EQ module's free functions.
class CInvSlotWnd;
void CreateEQInvSlot(CInvSlotWnd* arg) { g_pInvSlotMgr->CreateInvSlot((void*)(arg)); } // 0x00437471; 0x0063d6b4; 0x00422f42
