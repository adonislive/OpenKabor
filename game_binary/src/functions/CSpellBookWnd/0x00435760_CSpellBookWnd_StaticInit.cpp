// 0x00435760 static-init thunk of CSpellBookWnd_c_tiEmpty, the CUITextureInfo object at 0x006306c8: calls its init 0x0043576a, then jumps to its register
// function 0x0043578a (atexit of the destroy function 0x00435796). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb114); one file per thunk in address order gives the table's order.
void __cdecl CSpellBookWnd_DynamicInitializer();   // init 0x0043576a
void __cdecl CSpellBookWnd_RegisterAtexit();   // register 0x0043578a

// 0x00435760
void __cdecl CSpellBookWnd_StaticInit() { CSpellBookWnd_DynamicInitializer(); CSpellBookWnd_RegisterAtexit(); }   // 0x0043578a; 0x0043576a; 0x00435760

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSpellBookWnd_InitSlot)() = CSpellBookWnd_StaticInit;   // 0x00435760; 0x005fb114 (static-init table slot)
#pragma data_seg()
