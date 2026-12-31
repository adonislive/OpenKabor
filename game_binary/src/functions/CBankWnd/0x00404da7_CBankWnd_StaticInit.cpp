// 0x00404da7 static-init thunk of CBankWnd_c_tiEmpty, the CUITextureInfo object at 0x006300f0: calls its init 0x00404db1, then jumps to its register
// function 0x00404dd1 (atexit of the destroy function 0x00404ddd). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb030); one file per thunk in address order gives the table's order.
void __cdecl CBankWnd_DynamicInitializer();   // init 0x00404db1
void __cdecl CBankWnd_RegisterAtexit();   // register 0x00404dd1

// 0x00404da7
void __cdecl CBankWnd_StaticInit() { CBankWnd_DynamicInitializer(); CBankWnd_RegisterAtexit(); }   // 0x00404dd1; 0x00404db1; 0x00404da7

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBankWnd_InitSlot)() = CBankWnd_StaticInit;   // 0x00404da7; 0x005fb030 (static-init table slot)
#pragma data_seg()
