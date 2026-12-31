#include "CExploreModeWnd.h"

// 0x00419e3c CExploreModeWnd::Deactivate (callgraph says 27B, real logic ~17B)
// Disasm:
//   00419e3c  80a13401000000  and byte ptr [ecx + 0x134], 0   ; 7B
//   00419e43  6a01            push 1                           ; 2B
//   00419e45  6a00            push 0                           ; 2B
//   00419e47  e8c4841500      call 0x572310                    ; 5B (CXWnd::Show)
//   00419e4c  c3              ret                              ; 1B
//   --- 17B function logic ---
//   00419e4d-56  e805000000 e920000000  ; phantom CALL/JMP - stranded bytes


void CExploreModeWnd::Deactivate()   // 0x00419e3c
{
    Activated = 0;          // AND [this+0x134], 0 (1 zero use → AND encoding)
    Show(0, 1); // 0x00572310
}

#include "CTargetWnd.h"
void CTargetWnd::Deactivate()   // CTargetWnd vtable 0x005e6f68 slot 34 = 0x00419e3c: the same code (m_active +0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CAAWnd.h"
void CAAWnd::Deactivate()   // CAAWnd vtable 0x005e3430 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CBookWnd.h"
void CBookWnd::Deactivate()   // CBookWnd vtable 0x005e3c98 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CBreathWnd.h"
void CBreathWnd::Deactivate()   // CBreathWnd vtable 0x005e3d9c slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CBuffWindow.h"
void CBuffWindow::Deactivate()   // CBuffWindow vtable 0x005e3ea0 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CCastSpellWnd.h"
void CCastSpellWnd::Deactivate()   // CCastSpellWnd vtable 0x005e41ac slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CCastingWnd.h"
void CCastingWnd::Deactivate()   // CCastingWnd vtable 0x005e40a8 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CCompassWnd.h"
void CCompassWnd::Deactivate()   // CCompassWnd vtable 0x005e46f8 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CGroupWnd.h"
void CGroupWnd::Deactivate()   // CGroupWnd vtable 0x005e5470 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CContainerWnd.h"
void CContainerWnd::Deactivate()   // CContainerWnd vtable 0x005e4920 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CPlayerWnd.h"
void CPlayerWnd::Deactivate()   // CPlayerWnd vtable 0x005e651c slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CHelpWnd.h"
void CHelpWnd::Deactivate()   // CHelpWnd vtable 0x005e5574 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CHotButtonWnd.h"
void CHotButtonWnd::Deactivate()   // CHotButtonWnd vtable 0x005e5678 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CLoadskinWnd.h"
void CLoadskinWnd::Deactivate()   // CLoadskinWnd vtable 0x005e5ba8 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CNoteWnd.h"
void CNoteWnd::Deactivate()   // CNoteWnd vtable 0x005e5fc8 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CPetInfoWnd.h"
void CPetInfoWnd::Deactivate()   // CPetInfoWnd vtable 0x005e6210 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CQuantityWnd.h"
void CQuantityWnd::Deactivate()   // CQuantityWnd vtable 0x005e6620 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CSkillsWnd.h"
void CSkillsWnd::Deactivate()   // CSkillsWnd vtable 0x005e6b3c slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CVideoModesWnd.h"
void CVideoModesWnd::Deactivate()   // CVideoModesWnd vtable 0x005e7584 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CTrackingWnd.h"
void CTrackingWnd::Deactivate()   // CTrackingWnd vtable 0x005e726c slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}

#include "CSocialEditWnd.h"
void CSocialEditWnd::Deactivate()   // CSocialEditWnd vtable 0x005e6c40 slot 34 = 0x00419e3c: the same code (+0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    Activated = 0;
    Show(0, 1); // 0x00572310
}
