#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059daa0 static-init thunk of CParamFrame_c_tiEmpty2, the CUITextureInfo object at 0x00809fc0: calls its init 0x0059dab0, then jumps to its register
// function 0x0059dad0 (atexit of the destroy function 0x0059dae0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1dc); one file per thunk in address order gives the table's order.
void __cdecl CParamFrame_DynamicInitializer2();   // init 0x0059dab0
void __cdecl CParamFrame_RegisterAtexit2();   // register 0x0059dad0

// 0x0059daa0
void __cdecl CParamFrame_StaticInit2() { CParamFrame_DynamicInitializer2(); CParamFrame_RegisterAtexit2(); }   // 0x0059dad0; 0x0059dab0; 0x0059daa0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CParamFrame_InitSlot2)() = CParamFrame_StaticInit2;   // 0x0059daa0; 0x005fb1dc (static-init table slot)
#pragma data_seg()
