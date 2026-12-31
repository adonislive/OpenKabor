#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a1e30 static-init thunk of CComboWnd_c_tiEmpty, the CUITextureInfo object at 0x00809ff8: calls its init 0x005a1e40, then jumps to its register
// function 0x005a1e60 (atexit of the destroy function 0x005a1e70). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb200); one file per thunk in address order gives the table's order.
void __cdecl CComboWnd_DynamicInitializer();   // init 0x005a1e40
void __cdecl CComboWnd_RegisterAtexit();   // register 0x005a1e60

// 0x005a1e30
void __cdecl CComboWnd_StaticInit() { CComboWnd_DynamicInitializer(); CComboWnd_RegisterAtexit(); }   // 0x005a1e60; 0x005a1e40; 0x005a1e30

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CComboWnd_InitSlot)() = CComboWnd_StaticInit;   // 0x005a1e30; 0x005fb200 (static-init table slot)
#pragma data_seg()
