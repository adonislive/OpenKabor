#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c1a90 static-init thunk of CXMLData_c_tiEmpty, the CUITextureInfo object at 0x0080a108: calls its init 0x005c1aa0, then jumps to its register
// function 0x005c1ac0 (atexit of the destroy function 0x005c1ad0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb238); one file per thunk in address order gives the table's order.
void __cdecl CXMLData_DynamicInitializer();   // init 0x005c1aa0
void __cdecl CXMLData_RegisterAtexit();   // register 0x005c1ac0

// 0x005c1a90
void __cdecl CXMLData_StaticInit() { CXMLData_DynamicInitializer(); CXMLData_RegisterAtexit(); }   // 0x005c1ac0; 0x005c1aa0; 0x005c1a90

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXMLData_InitSlot)() = CXMLData_StaticInit;   // 0x005c1a90; 0x005fb238 (static-init table slot)
#pragma data_seg()
