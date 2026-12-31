// 0x0042fc49 static-init thunk of the CUITextureInfo object at 0x00630620: calls its init 0x0042fc53, then jumps to its register
// function 0x0042fc73 (atexit of the destroy function 0x0042fc7f). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0f8); one file per thunk in address order gives the table's order.
void __cdecl CRaidOptionsWnd_DynamicInitializer();   // init 0x0042fc53
void __cdecl CRaidOptionsWnd_RegisterAtexit();   // register 0x0042fc73

// 0x0042fc49
void __cdecl CRaidOptionsWnd_StaticInit() { CRaidOptionsWnd_DynamicInitializer(); CRaidOptionsWnd_RegisterAtexit(); }   // 0x0042fc73; 0x0042fc53; 0x0042fc49

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CRaidOptionsWnd_InitSlot)() = CRaidOptionsWnd_StaticInit;   // 0x0042fc49; 0x005fb0f8 (static-init table slot)
#pragma data_seg()
