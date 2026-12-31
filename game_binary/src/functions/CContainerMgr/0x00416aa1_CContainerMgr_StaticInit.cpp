// 0x00416aa1 static-init thunk of the CUITextureInfo object at 0x00630308: calls its init 0x00416aab, then jumps to its register
// function 0x00416acb (atexit of the destroy function 0x00416ad7). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb074); one file per thunk in address order gives the table's order.
void __cdecl CContainerMgr_DynamicInitializer();   // init 0x00416aab
void __cdecl CContainerMgr_RegisterAtexit();   // register 0x00416acb

// 0x00416aa1
void __cdecl CContainerMgr_StaticInit() { CContainerMgr_DynamicInitializer(); CContainerMgr_RegisterAtexit(); }   // 0x00416acb; 0x00416aab; 0x00416aa1

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CContainerMgr_InitSlot)() = CContainerMgr_StaticInit;   // 0x00416aa1; 0x005fb074 (static-init table slot)
#pragma data_seg()
