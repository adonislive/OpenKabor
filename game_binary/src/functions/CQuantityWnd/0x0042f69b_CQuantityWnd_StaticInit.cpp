// 0x0042f69b static-init thunk of the CUITextureInfo object at 0x00630608: calls its init 0x0042f6a5, then jumps to its register
// function 0x0042f6c5 (atexit of the destroy function 0x0042f6d1). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0f4); one file per thunk in address order gives the table's order.
void __cdecl CQuantityWnd_DynamicInitializer();   // init 0x0042f6a5
void __cdecl CQuantityWnd_RegisterAtexit();   // register 0x0042f6c5

// 0x0042f69b
void __cdecl CQuantityWnd_StaticInit() { CQuantityWnd_DynamicInitializer(); CQuantityWnd_RegisterAtexit(); }   // 0x0042f6c5; 0x0042f6a5; 0x0042f69b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CQuantityWnd_InitSlot)() = CQuantityWnd_StaticInit;   // 0x0042f69b; 0x005fb0f4 (static-init table slot)
#pragma data_seg()
