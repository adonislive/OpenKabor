// 0x0043bd45 static-init thunk of CVideoModesWnd_c_tiEmpty, the CUITextureInfo object at 0x00630e70: calls its init 0x0043bd4f, then jumps to its register
// function 0x0043bd6f (atexit of the destroy function 0x0043bd7b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb138); one file per thunk in address order gives the table's order.
void __cdecl CVideoModesWnd_DynamicInitializer();   // init 0x0043bd4f
void __cdecl CVideoModesWnd_RegisterAtexit();   // register 0x0043bd6f

// 0x0043bd45
void __cdecl CVideoModesWnd_StaticInit() { CVideoModesWnd_DynamicInitializer(); CVideoModesWnd_RegisterAtexit(); }   // 0x0043bd6f; 0x0043bd4f; 0x0043bd45

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CVideoModesWnd_InitSlot)() = CVideoModesWnd_StaticInit;   // 0x0043bd45; 0x005fb138 (static-init table slot)
#pragma data_seg()
