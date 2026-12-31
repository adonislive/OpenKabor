// 0x004229e9 static-init thunk of CInvSlot_c_tiEmpty, the CUITextureInfo object at 0x006304d0: calls its init 0x004229f3, then jumps to its register
// function 0x00422a13 (atexit of the destroy function 0x00422a1f). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0c0); one file per thunk in address order gives the table's order.
void __cdecl CInvSlot_DynamicInitializer();   // init 0x004229f3
void __cdecl CInvSlot_RegisterAtexit();   // register 0x00422a13

// 0x004229e9
void __cdecl CInvSlot_StaticInit() { CInvSlot_DynamicInitializer(); CInvSlot_RegisterAtexit(); }   // 0x00422a13; 0x004229f3; 0x004229e9

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CInvSlot_InitSlot)() = CInvSlot_StaticInit;   // 0x004229e9; 0x005fb0c0 (static-init table slot)
#pragma data_seg()
