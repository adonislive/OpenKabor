// 0x0049c23a AIStubCallback: EQBBoard msg-type filter2  (25B original)
// Disassembly (25B):
//   mov eax,[esp+4]; mov eax,[eax]   ; m = *(int*)arg1
//   cmp eax,0x40; jl  L_ret0         ; m<0x40 -> return 0
//   cmp eax,0x41; jg  L_ret0         ; m>0x41 -> return 0
//   push 1; pop eax; ret             ; (0x40 or 0x41) -> return 1
//  L_ret0: xor eax,eax; ret           ; return 0

extern "C" int __cdecl AIStubCallback(int* msgPtr, int unused, int param3)   // 0x0049c23a
{
    switch (*msgPtr)
    {
    case 0x40:
    case 0x41:
        return 1;
    }
    return 0;
}
