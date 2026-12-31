// 0x00437f05 static-init thunk of the CUITextureInfo object at 0x00630e10: calls its init 0x00437f0f, then jumps to its register
// function 0x00437f2f (atexit of the destroy function 0x00437f3b). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb128); one file per thunk in address order gives the table's order.
void __cdecl CTimeLeftWnd_DynamicInitializer();   // init 0x00437f0f
void __cdecl CTimeLeftWnd_RegisterAtexit();   // register 0x00437f2f

// 0x00437f05
void __cdecl CTimeLeftWnd_StaticInit() { CTimeLeftWnd_DynamicInitializer(); CTimeLeftWnd_RegisterAtexit(); }   // 0x00437f2f; 0x00437f0f; 0x00437f05

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTimeLeftWnd_InitSlot)() = CTimeLeftWnd_StaticInit;   // 0x00437f05; 0x005fb128 (static-init table slot)
#pragma data_seg()
