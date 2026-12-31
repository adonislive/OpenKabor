#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059da50 static-init thunk of CParamFrame_c_tiEmpty, the CUITextureInfo object at 0x00809da0: calls its init 0x0059da60, then jumps to its register
// function 0x0059da80 (atexit of the destroy function 0x0059da90). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1d8); one file per thunk in address order gives the table's order.
void __cdecl CParamFrame_DynamicInitializer();   // init 0x0059da60
void __cdecl CParamFrame_RegisterAtexit();   // register 0x0059da80

// 0x0059da50
void __cdecl CParamFrame_StaticInit() { CParamFrame_DynamicInitializer(); CParamFrame_RegisterAtexit(); }   // 0x0059da80; 0x0059da60; 0x0059da50

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CParamFrame_InitSlot)() = CParamFrame_StaticInit;   // 0x0059da50; 0x005fb1d8 (static-init table slot)
#pragma data_seg()
