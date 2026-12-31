// 0x0040a06a static-init thunk of the CUITextureInfo object at 0x00630218: calls its init 0x0040a074, then jumps to its register
// function 0x0040a094 (atexit of the destroy function 0x0040a0a0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb04c); one file per thunk in address order gives the table's order.
void __cdecl CBugReportWnd_DynamicInitializer();   // init 0x0040a074
void __cdecl CBugReportWnd_RegisterAtexit();   // register 0x0040a094

// 0x0040a06a
void __cdecl CBugReportWnd_StaticInit() { CBugReportWnd_DynamicInitializer(); CBugReportWnd_RegisterAtexit(); }   // 0x0040a094; 0x0040a074; 0x0040a06a

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CBugReportWnd_InitSlot)() = CBugReportWnd_StaticInit;   // 0x0040a06a; 0x005fb04c (static-init table slot)
#pragma data_seg()
