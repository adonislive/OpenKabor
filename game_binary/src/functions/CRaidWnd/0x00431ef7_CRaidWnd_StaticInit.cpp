// 0x00431ef7 static-init thunk of CRaidWnd_c_tiEmpty, the CUITextureInfo object at 0x00630638: calls its init 0x00431f01, then jumps to its register
// function 0x00431f21 (atexit of the destroy function 0x00431f2d). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0fc); one file per thunk in address order gives the table's order.
void __cdecl CRaidWnd_DynamicInitializer();   // init 0x00431f01
void __cdecl CRaidWnd_RegisterAtexit();   // register 0x00431f21

// 0x00431ef7
void __cdecl CRaidWnd_StaticInit() { CRaidWnd_DynamicInitializer(); CRaidWnd_RegisterAtexit(); }   // 0x00431f21; 0x00431f01; 0x00431ef7

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CRaidWnd_InitSlot)() = CRaidWnd_StaticInit;   // 0x00431ef7; 0x005fb0fc (static-init table slot)
#pragma data_seg()
