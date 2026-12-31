#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a4810 static-init thunk of CEditWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a010: calls its init 0x005a4820, then jumps to its register
// function 0x005a4840 (atexit of the destroy function 0x005a4850). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb208); one file per thunk in address order gives the table's order.
void __cdecl CEditWnd_DynamicInitializer();   // init 0x005a4820
void __cdecl CEditWnd_RegisterAtexit();   // register 0x005a4840

// 0x005a4810
void __cdecl CEditWnd_StaticInit() { CEditWnd_DynamicInitializer(); CEditWnd_RegisterAtexit(); }   // 0x005a4840; 0x005a4820; 0x005a4810

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEditWnd_InitSlot)() = CEditWnd_StaticInit;   // 0x005a4810; 0x005fb208 (static-init table slot)
#pragma data_seg()
