// 0x00408bae static-init thunk of the CUITextureInfo object at 0x006301d0: calls its init 0x00408bb8, then jumps to its register
// function 0x00408bd8 (atexit of the destroy function 0x00408be4). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb040); one file per thunk in address order gives the table's order.
void __cdecl CBookWnd_DynamicInitializer();   // init 0x00408bb8
void __cdecl CBookWnd_RegisterAtexit();   // register 0x00408bd8

// 0x00408bae
void __cdecl CBookWnd_StaticInit() { CBookWnd_DynamicInitializer(); CBookWnd_RegisterAtexit(); }   // 0x00408bd8; 0x00408bb8; 0x00408bae

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBookWnd_InitSlot)() = CBookWnd_StaticInit;   // 0x00408bae; 0x005fb040 (static-init table slot)
#pragma data_seg()
