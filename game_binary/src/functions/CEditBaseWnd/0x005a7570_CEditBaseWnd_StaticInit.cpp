#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a7570 static-init thunk of CEditBaseWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a088: calls its init 0x005a7580, then jumps to its register
// function 0x005a75a0 (atexit of the destroy function 0x005a75b0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb21c); one file per thunk in address order gives the table's order.
void __cdecl CEditBaseWnd_DynamicInitializer();   // init 0x005a7580
void __cdecl CEditBaseWnd_RegisterAtexit();   // register 0x005a75a0

// 0x005a7570
void __cdecl CEditBaseWnd_StaticInit() { CEditBaseWnd_DynamicInitializer(); CEditBaseWnd_RegisterAtexit(); }   // 0x005a75a0; 0x005a7580; 0x005a7570

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEditBaseWnd_InitSlot)() = CEditBaseWnd_StaticInit;   // 0x005a7570; 0x005fb21c (static-init table slot)
#pragma data_seg()
