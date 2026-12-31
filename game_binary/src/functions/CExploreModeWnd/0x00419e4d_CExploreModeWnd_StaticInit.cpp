// 0x00419e4d static-init thunk of the CUITextureInfo object at 0x006303b0: calls its init 0x00419e57, then jumps to its register
// function 0x00419e77 (atexit of the destroy function 0x00419e83). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb090); one file per thunk in address order gives the table's order.
void __cdecl CExploreModeWnd_DynamicInitializer();   // init 0x00419e57
void __cdecl CExploreModeWnd_RegisterAtexit();   // register 0x00419e77

// 0x00419e4d
void __cdecl CExploreModeWnd_StaticInit() { CExploreModeWnd_DynamicInitializer(); CExploreModeWnd_RegisterAtexit(); }   // 0x00419e77; 0x00419e57; 0x00419e4d

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CExploreModeWnd_InitSlot)() = CExploreModeWnd_StaticInit;   // 0x00419e4d; 0x005fb090 (static-init table slot)
#pragma data_seg()
