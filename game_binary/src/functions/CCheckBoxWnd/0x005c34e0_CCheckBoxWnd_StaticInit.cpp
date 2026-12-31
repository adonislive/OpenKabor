#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c34e0 static-init thunk of CCheckBoxWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a1b0: calls its init 0x005c34f0, then jumps to its register
// function 0x005c3510 (atexit of the destroy function 0x005c3520). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb24c); one file per thunk in address order gives the table's order.
void __cdecl CCheckBoxWnd_DynamicInitializer();   // init 0x005c34f0
void __cdecl CCheckBoxWnd_RegisterAtexit();   // register 0x005c3510

// 0x005c34e0
void __cdecl CCheckBoxWnd_StaticInit() { CCheckBoxWnd_DynamicInitializer(); CCheckBoxWnd_RegisterAtexit(); }   // 0x005c3510; 0x005c34f0; 0x005c34e0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCheckBoxWnd_InitSlot)() = CCheckBoxWnd_StaticInit;   // 0x005c34e0; 0x005fb24c (static-init table slot)
#pragma data_seg()
