#include "CRaidWnd.h"

// 0x0042ffe1 CRaidWnd_Deactivate
// XOR EAX,EAX; CMP [ECX+0x104],EAX; JZ end; PUSH 1; PUSH 0;
// MOV BYTE [ECX+0x134],AL; CALL thiscall; end: RET

#include "CXWnd.h"

void CRaidWnd::Deactivate()   // 0x0042ffe1
{
    if ((int)SidlPiece) {
        Activated = 0;
        Show(0, 1); // 0x00572310
    }
}

#include "CRaidOptionsWnd.h"
void CRaidOptionsWnd::Deactivate()   // CRaidOptionsWnd vtable 0x005e6724 slot 34 = 0x0042ffe1: the same code (if +0x104: +0x134 = 0, Show(0, 1)), folded (compiler_generated.txt fold line)
{
    if ((int)SidlPiece) {
        Activated = 0;
        Show(0, 1); // 0x00572310
    }
}
