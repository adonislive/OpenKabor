#include "CPetitionQWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0042e24a CPetitionQWnd_UndoCheckout
// thiscall: ECX=this, 0 stack params (RET / no RET N)
// PUSH ESI; PUSH 1; MOV ESI,ECX; PUSH 0x12
// MOV ECX,[0x007f9490] -> StringTable
// PUSH 0; PUSH 0x428a
// CALL StringTable_getString -> returns char* in EAX
// MOV ECX,[0x00809478] -> dsp_chat object
// PUSH EAX; CALL CEverQuest::dsp_chat 0x00537f99
// PUSH 1; LEA EAX,[ESI+0x1ac]; PUSH 4; PUSH EAX
// PUSH 0x419f; PUSH 0x7952fc
// CALL send_message (cdecl); ADD ESP,0x14
// MOV ECX,ESI; PUSH 0; PUSH 1
// CALL SetButtonsForPetition (thiscall, RET 8)
// MOV ECX,ESI; CALL ClearCurrentPetition 0x0042e2a0 (thiscall, RET 0)
// POP ESI; RET

// StringTable_getString: thiscall on [0x007f9490], params: (int id, int zero, int one)
// push order: PUSH 1, PUSH 0x12, PUSH 0, PUSH 0x428a -> RET? Let me recheck.
// Actually: PUSH 1; PUSH 0x12; MOV ECX,[0x007f9490]; PUSH 0; PUSH 0x428a; CALL
// So stack params are: 0x428a, 0, 0x12, 1 (right to left: id=0x428a, p2=0, p3=0x12, p4=1)
// Wait - getString is thiscall with RET N. Let me check its RET.

// Actually looking at the push order before CALL 0x00550efe:
// PUSH 1 (pushed first, highest on stack)
// PUSH 0x12
// MOV ECX,[0x007f9490]
// PUSH 0
// PUSH 0x428a
// CALL getString
// So right-to-left: param1=0x428a, param2=0, param3=0x12, param4=1

// CEverQuest::dsp_chat 0x00537f99: a member call on [0x00809478], param: char* (PUSH EAX)
// send_message: cdecl, 5 params (ADD ESP,0x14 = 20 bytes = 5*4)

#include "StringTable.h"

#include "CEverQuest.h"

extern "C" void __cdecl send_message(int addr, int opcode, void* data, int size, int flag);   // 0x0054e51a


void CPetitionQWnd::UndoCheckout()   // 0x0042e24a
{
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_UNDOING_CHECK_OUT, 0), 0x12, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    send_message((int)&g_world, OP_PetitionUndoCheckout, (char*)&Petition, 4, 1);   // 0x0054e51a
    SetButtonsForPetition(1, 0); // 0x0042e5a4
    ClearCurrentPetition();   // 0x0042e2a0
}
