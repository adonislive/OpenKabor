// 0x0041550e static-init thunk of the CUITextureInfo object at 0x006302c0: calls its init 0x00415518, then jumps to its register
// function 0x00415538 (atexit of the destroy function 0x00415544). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb068); one file per thunk in address order gives the table's order.
void __cdecl CColorPickerWnd_DynamicInitializer();   // init 0x00415518
void __cdecl CColorPickerWnd_RegisterAtexit();   // register 0x00415538

// 0x0041550e
void __cdecl CColorPickerWnd_StaticInit() { CColorPickerWnd_DynamicInitializer(); CColorPickerWnd_RegisterAtexit(); }   // 0x00415538; 0x00415518; 0x0041550e

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CColorPickerWnd_InitSlot)() = CColorPickerWnd_StaticInit;   // 0x0041550e; 0x005fb068 (static-init table slot)
#pragma data_seg()
