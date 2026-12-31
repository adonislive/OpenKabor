#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005958d0 static-init thunk of CButtonWnd_c_tiEmpty, the CUITextureInfo object at 0x00809d60: calls its init 0x005958e0, then jumps to its register
// function 0x00595900 (atexit of the destroy function 0x00595910). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1cc); one file per thunk in address order gives the table's order.
void __cdecl CButtonWnd_DynamicInitializer();   // init 0x005958e0
void __cdecl CButtonWnd_RegisterAtexit();   // register 0x00595900

// 0x005958d0
void __cdecl CButtonWnd_StaticInit() { CButtonWnd_DynamicInitializer(); CButtonWnd_RegisterAtexit(); }   // 0x00595900; 0x005958e0; 0x005958d0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CButtonWnd_InitSlot)() = CButtonWnd_StaticInit;   // 0x005958d0; 0x005fb1cc (static-init table slot)
#pragma data_seg()
