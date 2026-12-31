#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00596800 static-init thunk of CTextureAnimation_c_tiEmpty, the CUITextureInfo object at 0x00809d88: calls its init 0x00596810, then jumps to its register
// function 0x00596830 (atexit of the destroy function 0x00596840). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1d0); one file per thunk in address order gives the table's order.
void __cdecl CTextureAnimation_DynamicInitializer();   // init 0x00596810
void __cdecl CTextureAnimation_RegisterAtexit();   // register 0x00596830

// 0x00596800
void __cdecl CTextureAnimation_StaticInit() { CTextureAnimation_DynamicInitializer(); CTextureAnimation_RegisterAtexit(); }   // 0x00596830; 0x00596810; 0x00596800

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTextureAnimation_InitSlot)() = CTextureAnimation_StaticInit;   // 0x00596800; 0x005fb1d0 (static-init table slot)
#pragma data_seg()
