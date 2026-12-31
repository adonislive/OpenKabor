// 0x00429376 static-init thunk of the CUITextureInfo object at 0x00630560: calls its init 0x00429380, then jumps to its register
// function 0x004293a0 (atexit of the destroy function 0x004293ac). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb0d8); one file per thunk in address order gives the table's order.
void __cdecl CMusicPlayerWnd_DynamicInitializer();   // init 0x00429380
void __cdecl CMusicPlayerWnd_RegisterAtexit();   // register 0x004293a0

// 0x00429376
void __cdecl CMusicPlayerWnd_StaticInit() { CMusicPlayerWnd_DynamicInitializer(); CMusicPlayerWnd_RegisterAtexit(); }   // 0x004293a0; 0x00429380; 0x00429376

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CMusicPlayerWnd_InitSlot)() = CMusicPlayerWnd_StaticInit;   // 0x00429376; 0x005fb0d8 (static-init table slot)
#pragma data_seg()
