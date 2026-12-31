// 0x004232f1 static-init thunk of the CUITextureInfo object at 0x006304e8: calls its init 0x004232fb, then jumps to its register
// function 0x0042331b (atexit of the destroy function 0x00423327). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0c4); one file per thunk in address order gives the table's order.
void __cdecl CInvSlotMgr_DynamicInitializer();   // init 0x004232fb
void __cdecl CInvSlotMgr_RegisterAtexit();   // register 0x0042331b

// 0x004232f1
void __cdecl CInvSlotMgr_StaticInit() { CInvSlotMgr_DynamicInitializer(); CInvSlotMgr_RegisterAtexit(); }   // 0x0042331b; 0x004232fb; 0x004232f1

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CInvSlotMgr_InitSlot)() = CInvSlotMgr_StaticInit;   // 0x004232f1; 0x005fb0c4 (static-init table slot)
#pragma data_seg()
