// 0x0041f8ad static-init thunk of the CUITextureInfo object at 0x00630470: calls its init 0x0041f8b7, then jumps to its register
// function 0x0041f8d7 (atexit of the destroy function 0x0041f8e3). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0b0); one file per thunk in address order gives the table's order.
void __cdecl CHelpWnd_DynamicInitializer();   // init 0x0041f8b7
void __cdecl CHelpWnd_RegisterAtexit();   // register 0x0041f8d7

// 0x0041f8ad
void __cdecl CHelpWnd_StaticInit() { CHelpWnd_DynamicInitializer(); CHelpWnd_RegisterAtexit(); }   // 0x0041f8d7; 0x0041f8b7; 0x0041f8ad

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CHelpWnd_InitSlot)() = CHelpWnd_StaticInit;   // 0x0041f8ad; 0x005fb0b0 (static-init table slot)
#pragma data_seg()
