
// 0x00426788 CLootWnd_WndNotification
// Disasm:
//   00426788  837c240801                  CMP  [esp+8], 1                ; 5B  if (p2 == 1)
//   0042678d  8b442404                    MOV  eax, [esp+4]              ; 4B  eax = p1 (load between CMP/Jcc - natural)
//   00426791  7514                        JNE  0x4267a7                  ; 2B  -> tail call branch
//   00426793  3b81b0020000                CMP  eax, [ecx+0x2b0]          ; 6B  if (p1 == this->field_2B0)
//   00426799  750c                        JNE  0x4267a7                  ; 2B  -> tail call branch
//   0042679b  8b01                        MOV  eax, [ecx]                ; 2B  vtable
//   0042679d  ff9088000000                CALL [eax+0x88]                ; 6B  Deactivate (vtable entry 34)
//   004267a3  33c0                        XOR  eax, eax                  ; 2B  return 0
//   004267a5  eb0e                        JMP  0x4267b5                  ; 2B
//   ---tail---
//   004267a7  ff74240c                    PUSH [esp+0xc]                 ; 4B  param3
//   004267ab  ff74240c                    PUSH [esp+0xc]                 ; 4B  param2 (esp shifted, original p2 now at +0xc)
//   004267af  50                          PUSH eax                       ; 1B  param1 (still in eax from +0x4)
//   004267b0  e86b811400                  CALL 0x56e920                  ; 5B  CSidlScreenWnd::WndNotification
//   004267b5  c20c00                      RET  0xc                       ; 3B
//
// Pattern: thiscall (uses [ecx+0x2b0] and [ecx]), 3 stack params, returns int.
// Forwards to CSidlScreenWnd::WndNotification (parent class virtual override pattern).
// No ECX setup before CALL 0x56e920 → preserved this; parent method call.



#include "CLootWnd.h"
#include "CSidlScreenWnd.h"
int CLootWnd::WndNotification(CXWnd* p1, unsigned int p2, void* p3)   // 0x00426788
{
    if (p2 == 1 && (int)p1 == (int)DoneButton) {
        Deactivate();
        return 0;
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(p1, p2, p3); // 0x0056e920
}
