#include "CSelectorWnd.h"

// 0x00432129 CSelectorWnd_Deactivate
// AND BYTE [ECX+0x180], 0; PUSH 1; PUSH 0; CALL thiscall; RET

#include "CXWnd.h"

void CSelectorWnd::Deactivate()   // 0x00432129
{
    Activated &= 0;
    Show(0, 1); // 0x00572310
}
