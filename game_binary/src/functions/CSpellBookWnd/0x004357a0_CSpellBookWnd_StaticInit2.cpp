// Not CSpellBookWnd's chain: a source file of its own with no code left in our binary (its object 0x006306e8 comes after
// CSpellBookWnd's data and before Suite_EQ's 0x00630700; no source names the file), so it keeps the nearest named file's name.
// 0x004357a0 static-init thunk of CSpellBookWnd_c_tiEmpty2, the CUITextureInfo object at 0x006306e8: calls its init 0x004357aa, then jumps to its register
// function 0x004357ca (atexit of the destroy function 0x004357d6). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb118); one file per thunk in address order gives the table's order.
void __cdecl CSpellBookWnd_DynamicInitializer2();   // init 0x004357aa
void __cdecl CSpellBookWnd_RegisterAtexit2();   // register 0x004357ca

// 0x004357a0
void __cdecl CSpellBookWnd_StaticInit2() { CSpellBookWnd_DynamicInitializer2(); CSpellBookWnd_RegisterAtexit2(); }   // 0x004357ca; 0x004357aa; 0x004357a0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSpellBookWnd_InitSlot2)() = CSpellBookWnd_StaticInit2;   // 0x004357a0; 0x005fb118 (static-init table slot)
#pragma data_seg()
