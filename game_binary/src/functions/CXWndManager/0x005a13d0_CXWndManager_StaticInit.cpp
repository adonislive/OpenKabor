#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a13d0 static-init thunk of the CUITextureInfo object at 0x00809fd8: calls its init 0x005a13e0, then jumps to its register
// function 0x005a1400 (atexit of the destroy function 0x005a1410). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1fc); one file per thunk in address order gives the table's order.
void __cdecl CXWndManager_DynamicInitializer();   // init 0x005a13e0
void __cdecl CXWndManager_RegisterAtexit();   // register 0x005a1400

// 0x005a13d0
void __cdecl CXWndManager_StaticInit() { CXWndManager_DynamicInitializer(); CXWndManager_RegisterAtexit(); }   // 0x005a1400; 0x005a13e0; 0x005a13d0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXWndManager_InitSlot)() = CXWndManager_StaticInit;   // 0x005a13d0; 0x005fb1fc (static-init table slot)
#pragma data_seg()
