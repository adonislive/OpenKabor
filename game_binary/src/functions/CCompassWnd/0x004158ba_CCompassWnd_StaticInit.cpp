// 0x004158ba static-init thunk of the CUITextureInfo object at 0x006302d8: calls its init 0x004158c4, then jumps to its register
// function 0x004158e4 (atexit of the destroy function 0x004158f0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb06c); one file per thunk in address order gives the table's order.
void __cdecl CCompassWnd_DynamicInitializer();   // init 0x004158c4
void __cdecl CCompassWnd_RegisterAtexit();   // register 0x004158e4

// 0x004158ba
void __cdecl CCompassWnd_StaticInit() { CCompassWnd_DynamicInitializer(); CCompassWnd_RegisterAtexit(); }   // 0x004158e4; 0x004158c4; 0x004158ba

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCompassWnd_InitSlot)() = CCompassWnd_StaticInit;   // 0x004158ba; 0x005fb06c (static-init table slot)
#pragma data_seg()
