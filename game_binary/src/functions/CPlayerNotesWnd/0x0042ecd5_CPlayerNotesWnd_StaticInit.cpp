// 0x0042ecd5 static-init thunk of the CUITextureInfo object at 0x006305d8: calls its init 0x0042ecdf, then jumps to its register
// function 0x0042ecff (atexit of the destroy function 0x0042ed0b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0ec); one file per thunk in address order gives the table's order.
void __cdecl CPlayerNotesWnd_DynamicInitializer();   // init 0x0042ecdf
void __cdecl CPlayerNotesWnd_RegisterAtexit();   // register 0x0042ecff

// 0x0042ecd5
void __cdecl CPlayerNotesWnd_StaticInit() { CPlayerNotesWnd_DynamicInitializer(); CPlayerNotesWnd_RegisterAtexit(); }   // 0x0042ecff; 0x0042ecdf; 0x0042ecd5

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CPlayerNotesWnd_InitSlot)() = CPlayerNotesWnd_StaticInit;   // 0x0042ecd5; 0x005fb0ec (static-init table slot)
#pragma data_seg()
