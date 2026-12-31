// 0x0042d18a static-init thunk of the CUITextureInfo object at 0x006305a8: calls its init 0x0042d194, then jumps to its register
// function 0x0042d1b4 (atexit of the destroy function 0x0042d1c0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0e4); one file per thunk in address order gives the table's order.
void __cdecl CPetInfoWnd_DynamicInitializer();   // init 0x0042d194
void __cdecl CPetInfoWnd_RegisterAtexit();   // register 0x0042d1b4

// 0x0042d18a
void __cdecl CPetInfoWnd_StaticInit() { CPetInfoWnd_DynamicInitializer(); CPetInfoWnd_RegisterAtexit(); }   // 0x0042d1b4; 0x0042d194; 0x0042d18a

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CPetInfoWnd_InitSlot)() = CPetInfoWnd_StaticInit;   // 0x0042d18a; 0x005fb0e4 (static-init table slot)
#pragma data_seg()
