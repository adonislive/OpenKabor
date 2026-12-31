// 0x00429727 static-init thunk of the CUITextureInfo object at 0x00630578: calls its init 0x00429731, then jumps to its register
// function 0x00429751 (atexit of the destroy function 0x0042975d). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0dc); one file per thunk in address order gives the table's order.
void __cdecl CNoteWnd_DynamicInitializer();   // init 0x00429731
void __cdecl CNoteWnd_RegisterAtexit();   // register 0x00429751

// 0x00429727
void __cdecl CNoteWnd_StaticInit() { CNoteWnd_DynamicInitializer(); CNoteWnd_RegisterAtexit(); }   // 0x00429751; 0x00429731; 0x00429727

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CNoteWnd_InitSlot)() = CNoteWnd_StaticInit;   // 0x00429727; 0x005fb0dc (static-init table slot)
#pragma data_seg()
