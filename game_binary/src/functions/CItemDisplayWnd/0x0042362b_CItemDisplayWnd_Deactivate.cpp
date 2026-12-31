#include "CItemDisplayWnd.h"

// 0x0042362b CItemDisplayWnd_Deactivate
// PUSH ESI; PUSH 1; MOV ESI,ECX; PUSH 0; CALL thiscall; AND BYTE [ESI+0x140],0; POP ESI; RET

#include "CXWnd.h"

void CItemDisplayWnd::Deactivate()   // 0x0042362b
{
    Show(0, 1); // 0x00572310
    IsActivated &= 0;
}
