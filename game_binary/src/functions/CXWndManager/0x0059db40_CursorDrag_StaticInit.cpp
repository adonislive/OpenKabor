#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059db40 static-init thunk of g_CursorDrag, the CTextureAnimation at 0x00809f20 (Mac's CXWndManager::sm_curDrag): calls its init 0x0059db50, then jumps to its register function 0x0059db60 (atexit of the
// destroy function 0x0059db70). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1e4); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CursorDrag_DynamicInitializer();   // init 0x0059db50 (C linkage, as its file defines it)
void __cdecl CursorDrag_RegisterAtexit();   // register 0x0059db60

// 0x0059db40
void __cdecl CursorDrag_StaticInit() { CursorDrag_DynamicInitializer(); CursorDrag_RegisterAtexit(); }   // 0x0059db60; 0x0059db50; 0x0059db40

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CursorDrag_InitSlot)() = CursorDrag_StaticInit;   // 0x0059db40; 0x005fb1e4 (static-init table slot)
#pragma data_seg()
