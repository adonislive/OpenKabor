// 0x0050651e static-init thunk of EQItemList_c_tiEmpty2, the CUITextureInfo object at 0x0078c0b0: calls its init 0x00506528, then jumps to its register
// function 0x00506548 (atexit of the destroy function 0x00506554). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb164); one file per thunk in address order gives the table's order.
void __cdecl EQItemList_DynamicInitializer2();   // init 0x00506528
void __cdecl EQItemList_RegisterAtexit2();   // register 0x00506548

// 0x0050651e
void __cdecl EQItemList_StaticInit2() { EQItemList_DynamicInitializer2(); EQItemList_RegisterAtexit2(); }   // 0x00506548; 0x00506528; 0x0050651e

// 0x0050651e: its static-init table slot 0x005fb164 is in EQNameGen/0x00505832_BadNameFilter_StaticInit.cpp, before that file's own slot (eqgame's table lists them in that order)
