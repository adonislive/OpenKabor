// 0x00420dc1 static-init thunk of the CUITextureInfo object at 0x00630488: calls its init 0x00420dcb, then jumps to its register
// function 0x00420deb (atexit of the destroy function 0x00420df7). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0b4); one file per thunk in address order gives the table's order.
void __cdecl CHotButtonWnd_DynamicInitializer();   // init 0x00420dcb
void __cdecl CHotButtonWnd_RegisterAtexit();   // register 0x00420deb

// 0x00420dc1
void __cdecl CHotButtonWnd_StaticInit() { CHotButtonWnd_DynamicInitializer(); CHotButtonWnd_RegisterAtexit(); }   // 0x00420deb; 0x00420dcb; 0x00420dc1

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CHotButtonWnd_InitSlot)() = CHotButtonWnd_StaticInit;   // 0x00420dc1; 0x005fb0b4 (static-init table slot)
#pragma data_seg()
