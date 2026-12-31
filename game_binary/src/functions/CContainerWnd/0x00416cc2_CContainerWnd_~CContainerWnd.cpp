
// 0x00416cc2 CContainerWnd::~CContainerWnd
//
// Disassembly:
//   56                            PUSH ESI
//   6a 0a                         PUSH 0x0a               (loop counter trick)
//   c7 01 20 49 5e 00             MOV  [ECX], 0x005e4920  ; vptr
//   8d 81 3c 01 00 00             LEA  EAX, [ECX+0x13c]
//   5e                            POP  ESI                ; ESI = 0x0a
// loop_top:
//   8b 10                         MOV  EDX, [EAX]
//   85 d2                         TEST EDX, EDX
//   74 07                         JZ   skip
//   83 8a 00 01 00 00 ff          OR   [EDX+0x100], -1
// skip:
//   83 c0 04                      ADD  EAX, 4
//   4e                            DEC  ESI
//   75 ed                         JNZ  loop_top
//   8b 81 6c 01 00 00             MOV  EAX, [ECX+0x16c]
//   5e                            POP  ESI                ; restore
//   85 c0                         TEST EAX, EAX
//   74 07                         JZ   skip2
//   83 a0 38 01 00 00 00          AND  [EAX+0x138], 0
// skip2:
//   e9 84 79 15 00                JMP  0x0056e680         ; tail call base dtor

#include "CContainerWnd.h"
#include "CInvSlotWnd.h"
#include "CButtonWnd.h"

CContainerWnd::~CContainerWnd()   // 0x00416cc2
{
    int walkIdx = 0;
    int i = 10;
    do {
        if (ContainerSlot[walkIdx]) (ContainerSlot[walkIdx])->EQType |= -1;
        walkIdx++;
        i--;
    } while (i);
    if (ContainerIcon) ContainerIcon->ButtonTemplate.NormalDecal = 0;
}
