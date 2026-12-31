#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a6980 static-init thunk of CSpellGemWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a058: calls its init 0x005a6990, then jumps to its register
// function 0x005a69b0 (atexit of the destroy function 0x005a69c0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb214); one file per thunk in address order gives the table's order.
void __cdecl CSpellGemWnd_DynamicInitializer();   // init 0x005a6990
void __cdecl CSpellGemWnd_RegisterAtexit();   // register 0x005a69b0

// 0x005a6980
void __cdecl CSpellGemWnd_StaticInit() { CSpellGemWnd_DynamicInitializer(); CSpellGemWnd_RegisterAtexit(); }   // 0x005a69b0; 0x005a6990; 0x005a6980

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSpellGemWnd_InitSlot)() = CSpellGemWnd_StaticInit;   // 0x005a6980; 0x005fb214 (static-init table slot)
#pragma data_seg()
