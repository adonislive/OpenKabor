// 0x0041ee7f static-init thunk of the CUITextureInfo object at 0x00630440: calls its init 0x0041ee89, then jumps to its register
// function 0x0041eea9 (atexit of the destroy function 0x0041eeb5). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0a8); one file per thunk in address order gives the table's order.
void __cdecl CGiveWnd_DynamicInitializer();   // init 0x0041ee89
void __cdecl CGiveWnd_RegisterAtexit();   // register 0x0041eea9

// 0x0041ee7f
void __cdecl CGiveWnd_StaticInit() { CGiveWnd_DynamicInitializer(); CGiveWnd_RegisterAtexit(); }   // 0x0041eea9; 0x0041ee89; 0x0041ee7f

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CGiveWnd_InitSlot)() = CGiveWnd_StaticInit;   // 0x0041ee7f; 0x005fb0a8 (static-init table slot)
#pragma data_seg()
