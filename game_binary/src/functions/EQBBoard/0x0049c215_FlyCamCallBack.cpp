extern int g_0x0063be88; // global written when m == 0x3e
// 0x0049c215 FlyCamCallBack: EQBBoard msg-type filter1  (37B original)
// Disassembly (37B):
//   mov eax,[esp+4]; mov eax,[eax]   ; m = *(int*)arg1
//   cmp eax,0x3e; je  L_store        ; m==0x3e -> store arg3, return 0
//   cmp eax,0x3f; jle L_ret0         ; m<=0x3f -> return 0
//   cmp eax,0x41; jg  L_ret0         ; m>0x41  -> return 0
//   push 1; pop eax; ret             ; (0x40 or 0x41) -> return 1
//  L_store: mov eax,[esp+0xc]; mov [0x63be88],eax    ; g_0x0063be88 = arg3
//  L_ret0:  xor eax,eax; ret          ; return 0


extern "C" int __cdecl FlyCamCallBack(int* msgPtr, int unused, int param3)   // 0x0049c215
{
    switch (*msgPtr)
    {
    case 0x3e:
        g_0x0063be88 = param3;
        break;
    case 0x40:
    case 0x41:
        return 1;
    }
    return 0;
}
