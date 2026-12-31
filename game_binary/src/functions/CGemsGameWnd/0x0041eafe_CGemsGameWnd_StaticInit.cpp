// 0x0041eafe static-init thunk of the CUITextureInfo object at 0x00630428: calls its init 0x0041eb08, then jumps to its register
// function 0x0041eb28 (atexit of the destroy function 0x0041eb34). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0a4); one file per thunk in address order gives the table's order.
void __cdecl CGemsGameWnd_DynamicInitializer();   // init 0x0041eb08
void __cdecl CGemsGameWnd_RegisterAtexit();   // register 0x0041eb28

// 0x0041eafe
void __cdecl CGemsGameWnd_StaticInit() { CGemsGameWnd_DynamicInitializer(); CGemsGameWnd_RegisterAtexit(); }   // 0x0041eb28; 0x0041eb08; 0x0041eafe

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CGemsGameWnd_InitSlot)() = CGemsGameWnd_StaticInit;   // 0x0041eafe; 0x005fb0a4 (static-init table slot)
#pragma data_seg()
