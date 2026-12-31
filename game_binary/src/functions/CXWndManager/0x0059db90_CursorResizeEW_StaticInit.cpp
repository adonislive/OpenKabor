#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059db90 static-init thunk of g_CursorResizeEW, the CTextureAnimation at 0x00809ed0 (Mac's CXWndManager::sm_curResizeEW): calls its init 0x0059dba0, then jumps to its register function 0x0059dbb0 (atexit of the
// destroy function 0x0059dbc0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1e8); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CursorResizeEW_DynamicInitializer();   // init 0x0059dba0 (C linkage, as its file defines it)
void __cdecl CursorResizeEW_RegisterAtexit();   // register 0x0059dbb0

// 0x0059db90
void __cdecl CursorResizeEW_StaticInit() { CursorResizeEW_DynamicInitializer(); CursorResizeEW_RegisterAtexit(); }   // 0x0059dbb0; 0x0059dba0; 0x0059db90

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CursorResizeEW_InitSlot)() = CursorResizeEW_StaticInit;   // 0x0059db90; 0x005fb1e8 (static-init table slot)
#pragma data_seg()
