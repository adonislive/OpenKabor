#include "CAlarmWnd.h"

// 0x00403d82 CAlarmWnd_Deactivate
// Bytes:
//   80 a1 48 01 00 00 00  ; and byte ptr [ecx+0x148], 0
//   6a 01                  ; push 1
//   6a 00                  ; push 0
//   e8 7e e5 16 00         ; call 0x00572310 (CXWnd::Show)
//   c3                      ; ret
// Twin: CFeedbackWnd::Activate at 0x0041adc2 — Show(1,1) 0x00572310; field_144 = 1

#include "CXWnd.h"

void CAlarmWnd::Deactivate()   // 0x00403d82
{
    Unknown148 = 0;
    Show(0, 1); // 0x00572310
}
