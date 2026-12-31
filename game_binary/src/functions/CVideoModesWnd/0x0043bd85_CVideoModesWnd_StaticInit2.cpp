// Not CVideoModesWnd's chain: a source file of its own with no code left in our binary (its object 0x0063ae90 comes after
// CVideoModesWnd's data and before EQ_3DView's 0x0063aea4; no source names the file), so it keeps the nearest named file's name.
// 0x0043bd85 static-init thunk of CVideoModesWnd_c_tiEmpty2, the CUITextureInfo object at 0x0063ae90: calls its init 0x0043bd8f, then jumps to its register
// function 0x0043bdaf (atexit of the destroy function 0x0043bdbb). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb13c); one file per thunk in address order gives the table's order.
void __cdecl CVideoModesWnd_DynamicInitializer2();   // init 0x0043bd8f
void __cdecl CVideoModesWnd_RegisterAtexit2();   // register 0x0043bdaf

// 0x0043bd85
void __cdecl CVideoModesWnd_StaticInit2() { CVideoModesWnd_DynamicInitializer2(); CVideoModesWnd_RegisterAtexit2(); }   // 0x0043bdaf; 0x0043bd8f; 0x0043bd85

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CVideoModesWnd_InitSlot2)() = CVideoModesWnd_StaticInit2;   // 0x0043bd85; 0x005fb13c (static-init table slot)
#pragma data_seg()
