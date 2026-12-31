#include "CDisplay.h"
#include "CConfirmationDialog.h"

// 0x00415bad CConfirmationDialog_Draw
// thiscall, returns int, accesses [ecx+0x14c]
// Bytes:
//   8b 81 4c 01 00 00  MOV eax,[ecx+0x14c]
//   85 c0              TEST eax,eax
//   74 13              JE  +0x13
//   8b 15 10 95 7f 00  MOV edx,[0x7f9510]    ; g_pCDisplay
//   39 82 c8 00 00 00  CMP [edx+0xc8],eax
//   76 05              JBE +0x05
//   e8 c4 ff ff ff     CALL 0x415b8e          ; CConfirmationDialog::ExpireCurrentDialog
//   33 c0              XOR eax,eax
//   c3                 RET


int CConfirmationDialog::Draw()   // 0x00415bad
{
    int val = Timeout;
    if (val == 0) return 0;
    if (g_pDisplay->GameTimeMs<= (unsigned)val) return 0;
    ExpireCurrentDialog();   // 0x00415b8e
    return 0;
}
