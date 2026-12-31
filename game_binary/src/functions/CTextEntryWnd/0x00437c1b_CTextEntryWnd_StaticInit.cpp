// 0x00437c1b static-init thunk of the CUITextureInfo object at 0x00630df8: calls its init 0x00437c25, then jumps to its register
// function 0x00437c45 (atexit of the destroy function 0x00437c51). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb124); one file per thunk in address order gives the table's order.
void __cdecl CTextEntryWnd_DynamicInitializer();   // init 0x00437c25
void __cdecl CTextEntryWnd_RegisterAtexit();   // register 0x00437c45

// 0x00437c1b
void __cdecl CTextEntryWnd_StaticInit() { CTextEntryWnd_DynamicInitializer(); CTextEntryWnd_RegisterAtexit(); }   // 0x00437c45; 0x00437c25; 0x00437c1b

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTextEntryWnd_InitSlot)() = CTextEntryWnd_StaticInit;   // 0x00437c1b; 0x005fb124 (static-init table slot)
#pragma data_seg()
