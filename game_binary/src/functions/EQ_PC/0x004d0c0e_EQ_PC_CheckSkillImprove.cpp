// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004d0c0e EQ_PC_CheckSkillImprove [sweep_trivial]
#include "EQ_PC.h"
// Empty member (Mac EQ_PC::CheckSkillImprove(short, float)): ret 8 -- the same code EQ_Overlay's vtable slot 0 points at.
// 0x004d0c0e
void EQ_PC::CheckSkillImprove(short skillId, float amount)
{
}

#include "EQ_Overlay.h"
void EQ_Overlay::ProcessButton(short a, short b)   // EQ_Overlay vtable 0x005e7818 slot 0 = 0x004d0c0e: the same code (ret 8), folded (compiler_generated.txt fold line)
{
}

#include "CEverQuest.h"
void CEverQuest::CshOnBuddyStatusChange(int, int)   // CEverQuest vtable 0x005e8d74 slot 6 = 0x004d0c0e: the same code (ret 8), folded (compiler_generated.txt fold line)
{
}

#include "CInvSlot.h"
void CInvSlot::HandleLButtonUpAfterHeld(CXPoint pt)   // 0x004d0c0e: the same code (ret 8), folded; CInvSlotWnd::HandleLButtonUpAfterHeld 0x005a7d10 calls it
{
}

void CInvSlot::HandleRButtonDown(CXPoint pt)   // 0x004d0c0e: the same code (ret 8), folded; CInvSlotWnd::HandleRButtonDown 0x005a7dc0 calls it
{
}
