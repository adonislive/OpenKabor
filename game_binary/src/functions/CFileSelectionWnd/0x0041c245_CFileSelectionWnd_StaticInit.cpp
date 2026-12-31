// 0x0041c245 static-init thunk of CFileSelectionWnd_c_tiEmpty, the CUITextureInfo object at 0x006303f8: calls its init 0x0041c24f, then jumps to its register
// function 0x0041c26f (atexit of the destroy function 0x0041c27b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb09c); one file per thunk in address order gives the table's order.
void __cdecl CFileSelectionWnd_DynamicInitializer();   // init 0x0041c24f
void __cdecl CFileSelectionWnd_RegisterAtexit();   // register 0x0041c26f

// 0x0041c245
void __cdecl CFileSelectionWnd_StaticInit() { CFileSelectionWnd_DynamicInitializer(); CFileSelectionWnd_RegisterAtexit(); }   // 0x0041c26f; 0x0041c24f; 0x0041c245

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CFileSelectionWnd_InitSlot)() = CFileSelectionWnd_StaticInit;   // 0x0041c245; 0x005fb09c (static-init table slot)
#pragma data_seg()
