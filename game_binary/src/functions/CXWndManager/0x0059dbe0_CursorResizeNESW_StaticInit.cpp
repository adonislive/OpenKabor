#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059dbe0 static-init thunk of g_CursorResizeNESW, the CTextureAnimation at 0x00809e80 (Mac's CXWndManager::sm_curResizeNESW): calls its init 0x0059dbf0, then jumps to its register function 0x0059dc00 (atexit of the
// destroy function 0x0059dc10). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1ec); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CursorResizeNESW_DynamicInitializer();   // init 0x0059dbf0 (C linkage, as its file defines it)
void __cdecl CursorResizeNESW_RegisterAtexit();   // register 0x0059dc00

// 0x0059dbe0
void __cdecl CursorResizeNESW_StaticInit() { CursorResizeNESW_DynamicInitializer(); CursorResizeNESW_RegisterAtexit(); }   // 0x0059dc00; 0x0059dbf0; 0x0059dbe0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CursorResizeNESW_InitSlot)() = CursorResizeNESW_StaticInit;   // 0x0059dbe0; 0x005fb1ec (static-init table slot)
#pragma data_seg()
