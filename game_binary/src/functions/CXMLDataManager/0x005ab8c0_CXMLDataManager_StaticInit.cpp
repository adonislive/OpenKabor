#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005ab8c0 static-init thunk of CXMLDataManager_c_tiEmpty, the CUITextureInfo object at 0x0080a0f0: calls its init 0x005ab8d0, then jumps to its register
// function 0x005ab8f0 (atexit of the destroy function 0x005ab900). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb234); one file per thunk in address order gives the table's order.
void __cdecl CXMLDataManager_DynamicInitializer();   // init 0x005ab8d0
void __cdecl CXMLDataManager_RegisterAtexit();   // register 0x005ab8f0

// 0x005ab8c0
void __cdecl CXMLDataManager_StaticInit() { CXMLDataManager_DynamicInitializer(); CXMLDataManager_RegisterAtexit(); }   // 0x005ab8f0; 0x005ab8d0; 0x005ab8c0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXMLDataManager_InitSlot)() = CXMLDataManager_StaticInit;   // 0x005ab8c0; 0x005fb234 (static-init table slot)
#pragma data_seg()
