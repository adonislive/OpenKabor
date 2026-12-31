#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a7410 static-init thunk of CSliderWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a070: calls its init 0x005a7420, then jumps to its register
// function 0x005a7440 (atexit of the destroy function 0x005a7450). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb218); one file per thunk in address order gives the table's order.
void __cdecl CSliderWnd_DynamicInitializer();   // init 0x005a7420
void __cdecl CSliderWnd_RegisterAtexit();   // register 0x005a7440

// 0x005a7410
void __cdecl CSliderWnd_StaticInit() { CSliderWnd_DynamicInitializer(); CSliderWnd_RegisterAtexit(); }   // 0x005a7440; 0x005a7420; 0x005a7410

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSliderWnd_InitSlot)() = CSliderWnd_StaticInit;   // 0x005a7410; 0x005fb218 (static-init table slot)
#pragma data_seg()
