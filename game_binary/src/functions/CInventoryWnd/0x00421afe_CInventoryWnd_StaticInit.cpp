// 0x00421afe static-init thunk of the CUITextureInfo object at 0x006304b8: calls its init 0x00421b08, then jumps to its register
// function 0x00421b28 (atexit of the destroy function 0x00421b34). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0bc); one file per thunk in address order gives the table's order.
void __cdecl CInventoryWnd_DynamicInitializer();   // init 0x00421b08
void __cdecl CInventoryWnd_RegisterAtexit();   // register 0x00421b28

// 0x00421afe
void __cdecl CInventoryWnd_StaticInit() { CInventoryWnd_DynamicInitializer(); CInventoryWnd_RegisterAtexit(); }   // 0x00421b28; 0x00421b08; 0x00421afe

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CInventoryWnd_InitSlot)() = CInventoryWnd_StaticInit;   // 0x00421afe; 0x005fb0bc (static-init table slot)
#pragma data_seg()
