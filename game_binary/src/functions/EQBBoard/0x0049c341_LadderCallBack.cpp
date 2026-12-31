#include "CDisplay.h"
// 0x0049c341 LadderCallBack: SpriteCallBack filter B  (71B original)
// Disassembly (71B):
//   mov eax,[esp+4]; mov eax,[eax]      ; m = *(int*)arg1
//   cmp eax,0x3e; je  L_do
//   cmp eax,0x3f; jle L_ret0
//   cmp eax,0x41; jle L_ret1
//  L_ret0: xor eax,eax; ret
//  L_do: (m==0x3e)
//   fldz/push/fstp; fld1/push/fstp; mov ecx,[0x7f9510]; push [esp+0x14]
//   call 0x4b0486                       ; radius computed
//   push 6; push [actor]; fstp st(0)    ; discard radius
//   call [0x7f9ad4]                      ; g_0x007f9ad4(actor, 6)
//  L_ret1: push 1; pop eax; ret

#include "EQGfx_Dx8.h"   // t3dSetActorUserData

extern "C" int __cdecl LadderCallBack(int* msgType, int unused, int actorPtr)   // 0x0049c341
{
    int m = *msgType;
    if (m != 0x3e) {
        if (m > 0x3f && m <= 0x41) return 1;
        return 0;
    }
    (g_pDisplay)->SetActorBoundingRadius(actorPtr, 1.0f, 0.0f);  // radius discarded ; 0x004b0486
    t3dSetActorUserData(actorPtr, 6);   // 0x007f9ad4
    return 1;
}
