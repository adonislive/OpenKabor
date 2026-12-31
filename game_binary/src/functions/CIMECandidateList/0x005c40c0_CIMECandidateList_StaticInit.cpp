#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c40c0 static-init thunk of CIMECandidateList_c_tiEmpty, the CUITextureInfo object at 0x0080a310: calls its init 0x005c40d0, then jumps to its register
// function 0x005c40f0 (atexit of the destroy function 0x005c4100). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb25c); one file per thunk in address order gives the table's order.
void __cdecl CIMECandidateList_DynamicInitializer();   // init 0x005c40d0
void __cdecl CIMECandidateList_RegisterAtexit();   // register 0x005c40f0

// 0x005c40c0
void __cdecl CIMECandidateList_StaticInit() { CIMECandidateList_DynamicInitializer(); CIMECandidateList_RegisterAtexit(); }   // 0x005c40f0; 0x005c40d0; 0x005c40c0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CIMECandidateList_InitSlot)() = CIMECandidateList_StaticInit;   // 0x005c40c0; 0x005fb25c (static-init table slot)
#pragma data_seg()
