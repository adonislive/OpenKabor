// 0x0042124f static-init thunk of the CUITextureInfo object at 0x006304a0: calls its init 0x00421259, then jumps to its register
// function 0x00421279 (atexit of the destroy function 0x00421285). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0b8); one file per thunk in address order gives the table's order.
void __cdecl CInspectWnd_DynamicInitializer();   // init 0x00421259
void __cdecl CInspectWnd_RegisterAtexit();   // register 0x00421279

// 0x0042124f
void __cdecl CInspectWnd_StaticInit() { CInspectWnd_DynamicInitializer(); CInspectWnd_RegisterAtexit(); }   // 0x00421279; 0x00421259; 0x0042124f

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CInspectWnd_InitSlot)() = CInspectWnd_StaticInit;   // 0x0042124f; 0x005fb0b8 (static-init table slot)
#pragma data_seg()
