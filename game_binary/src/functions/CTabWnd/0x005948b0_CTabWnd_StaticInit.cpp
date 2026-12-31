#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005948b0 static-init thunk of the CUITextureInfo object at 0x00809d48: calls its init 0x005948c0, then jumps to its register
// function 0x005948e0 (atexit of the destroy function 0x005948f0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1c8); one file per thunk in address order gives the table's order.
void __cdecl CTabWnd_DynamicInitializer();   // init 0x005948c0
void __cdecl CTabWnd_RegisterAtexit();   // register 0x005948e0

// 0x005948b0
void __cdecl CTabWnd_StaticInit() { CTabWnd_DynamicInitializer(); CTabWnd_RegisterAtexit(); }   // 0x005948e0; 0x005948c0; 0x005948b0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTabWnd_InitSlot)() = CTabWnd_StaticInit;   // 0x005948b0; 0x005fb1c8 (static-init table slot)
#pragma data_seg()
