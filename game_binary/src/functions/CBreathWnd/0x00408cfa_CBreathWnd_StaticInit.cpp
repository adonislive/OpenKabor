// 0x00408cfa static-init thunk of the CUITextureInfo object at 0x006301e8: calls its init 0x00408d04, then jumps to its register
// function 0x00408d24 (atexit of the destroy function 0x00408d30). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb044); one file per thunk in address order gives the table's order.
void __cdecl CBreathWnd_DynamicInitializer();   // init 0x00408d04
void __cdecl CBreathWnd_RegisterAtexit();   // register 0x00408d24

// 0x00408cfa
void __cdecl CBreathWnd_StaticInit() { CBreathWnd_DynamicInitializer(); CBreathWnd_RegisterAtexit(); }   // 0x00408d24; 0x00408d04; 0x00408cfa

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBreathWnd_InitSlot)() = CBreathWnd_StaticInit;   // 0x00408cfa; 0x005fb044 (static-init table slot)
#pragma data_seg()
