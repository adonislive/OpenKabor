#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c3b70 static-init thunk of CIMEStatusBar_c_tiEmpty, the CUITextureInfo object at 0x0080a2f8: calls its init 0x005c3b80, then jumps to its register
// function 0x005c3ba0 (atexit of the destroy function 0x005c3bb0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb258); one file per thunk in address order gives the table's order.
void __cdecl CIMEStatusBar_DynamicInitializer();   // init 0x005c3b80
void __cdecl CIMEStatusBar_RegisterAtexit();   // register 0x005c3ba0

// 0x005c3b70
void __cdecl CIMEStatusBar_StaticInit() { CIMEStatusBar_DynamicInitializer(); CIMEStatusBar_RegisterAtexit(); }   // 0x005c3ba0; 0x005c3b80; 0x005c3b70

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CIMEStatusBar_InitSlot)() = CIMEStatusBar_StaticInit;   // 0x005c3b70; 0x005fb258 (static-init table slot)
#pragma data_seg()
