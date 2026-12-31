// 0x0042c28e static-init thunk of the CUITextureInfo object at 0x00630590: calls its init 0x0042c298, then jumps to its register
// function 0x0042c2b8 (atexit of the destroy function 0x0042c2c4). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0e0); one file per thunk in address order gives the table's order.
void __cdecl COptionsWnd_DynamicInitializer();   // init 0x0042c298
void __cdecl COptionsWnd_RegisterAtexit();   // register 0x0042c2b8

// 0x0042c28e
void __cdecl COptionsWnd_StaticInit() { COptionsWnd_DynamicInitializer(); COptionsWnd_RegisterAtexit(); }   // 0x0042c2b8; 0x0042c298; 0x0042c28e

#pragma data_seg(".CRT$XCU")
static void (__cdecl *COptionsWnd_InitSlot)() = COptionsWnd_StaticInit;   // 0x0042c28e; 0x005fb0e0 (static-init table slot)
#pragma data_seg()
