// 0x0042f160 static-init thunk of the CUITextureInfo object at 0x006305f0: calls its init 0x0042f16a, then jumps to its register
// function 0x0042f18a (atexit of the destroy function 0x0042f196). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0f0); one file per thunk in address order gives the table's order.
void __cdecl CPlayerWnd_DynamicInitializer();   // init 0x0042f16a
void __cdecl CPlayerWnd_RegisterAtexit();   // register 0x0042f18a

// 0x0042f160
void __cdecl CPlayerWnd_StaticInit() { CPlayerWnd_DynamicInitializer(); CPlayerWnd_RegisterAtexit(); }   // 0x0042f18a; 0x0042f16a; 0x0042f160

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CPlayerWnd_InitSlot)() = CPlayerWnd_StaticInit;   // 0x0042f160; 0x005fb0f0 (static-init table slot)
#pragma data_seg()
