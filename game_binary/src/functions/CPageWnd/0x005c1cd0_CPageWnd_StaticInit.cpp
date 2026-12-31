#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c1cd0 static-init thunk of CPageWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a120: calls its init 0x005c1ce0, then jumps to its register
// function 0x005c1d00 (atexit of the destroy function 0x005c1d10). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb23c); one file per thunk in address order gives the table's order.
void __cdecl CPageWnd_DynamicInitializer();   // init 0x005c1ce0
void __cdecl CPageWnd_RegisterAtexit();   // register 0x005c1d00

// 0x005c1cd0
void __cdecl CPageWnd_StaticInit() { CPageWnd_DynamicInitializer(); CPageWnd_RegisterAtexit(); }   // 0x005c1d00; 0x005c1ce0; 0x005c1cd0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CPageWnd_InitSlot)() = CPageWnd_StaticInit;   // 0x005c1cd0; 0x005fb23c (static-init table slot)
#pragma data_seg()
