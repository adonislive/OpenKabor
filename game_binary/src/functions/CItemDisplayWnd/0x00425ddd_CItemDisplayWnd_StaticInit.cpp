// 0x00425ddd static-init thunk of CItemDisplayWnd_c_tiEmpty, the CUITextureInfo object at 0x00630500: calls its init 0x00425de7, then jumps to its register
// function 0x00425e07 (atexit of the destroy function 0x00425e13). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0c8); one file per thunk in address order gives the table's order.
void __cdecl CItemDisplayWnd_DynamicInitializer();   // init 0x00425de7
void __cdecl CItemDisplayWnd_RegisterAtexit();   // register 0x00425e07

// 0x00425ddd
void __cdecl CItemDisplayWnd_StaticInit() { CItemDisplayWnd_DynamicInitializer(); CItemDisplayWnd_RegisterAtexit(); }   // 0x00425e07; 0x00425de7; 0x00425ddd

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CItemDisplayWnd_InitSlot)() = CItemDisplayWnd_StaticInit;   // 0x00425ddd; 0x005fb0c8 (static-init table slot)
#pragma data_seg()
