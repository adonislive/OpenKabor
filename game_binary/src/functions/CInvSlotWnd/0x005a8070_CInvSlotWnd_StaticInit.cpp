#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a8070 static-init thunk of CInvSlotWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a0a0: calls its init 0x005a8080, then jumps to its register
// function 0x005a80a0 (atexit of the destroy function 0x005a80b0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb220); one file per thunk in address order gives the table's order.
void __cdecl CInvSlotWnd_DynamicInitializer();   // init 0x005a8080
void __cdecl CInvSlotWnd_RegisterAtexit();   // register 0x005a80a0

// 0x005a8070
void __cdecl CInvSlotWnd_StaticInit() { CInvSlotWnd_DynamicInitializer(); CInvSlotWnd_RegisterAtexit(); }   // 0x005a80a0; 0x005a8080; 0x005a8070

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CInvSlotWnd_InitSlot)() = CInvSlotWnd_StaticInit;   // 0x005a8070; 0x005fb220 (static-init table slot)
#pragma data_seg()
