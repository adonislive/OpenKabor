#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005934a0 static-init thunk of CXMLSOMDocumentBase_c_tiEmpty, the CUITextureInfo object at 0x00809d30: calls its init 0x005934b0, then jumps to its register
// function 0x005934d0 (atexit of the destroy function 0x005934e0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1c4); one file per thunk in address order gives the table's order.
void __cdecl CXMLSOMDocumentBase_DynamicInitializer();   // init 0x005934b0
void __cdecl CXMLSOMDocumentBase_RegisterAtexit();   // register 0x005934d0

// 0x005934a0
void __cdecl CXMLSOMDocumentBase_StaticInit() { CXMLSOMDocumentBase_DynamicInitializer(); CXMLSOMDocumentBase_RegisterAtexit(); }   // 0x005934d0; 0x005934b0; 0x005934a0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXMLSOMDocumentBase_InitSlot)() = CXMLSOMDocumentBase_StaticInit;   // 0x005934a0; 0x005fb1c4 (static-init table slot)
#pragma data_seg()
