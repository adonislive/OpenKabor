// 0x00497749 static-init thunk of EQ_Requestor_c_tiEmpty, the CUITextureInfo object at 0x0063b378: calls its init 0x00497753, then jumps to its register
// function 0x00497773 (atexit of the destroy function 0x0049777f). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb144); one file per thunk in address order gives the table's order.
void __cdecl EQ_Requestor_DynamicInitializer();   // init 0x00497753
void __cdecl EQ_Requestor_RegisterAtexit();   // register 0x00497773

// 0x00497749
void __cdecl EQ_Requestor_StaticInit() { EQ_Requestor_DynamicInitializer(); EQ_Requestor_RegisterAtexit(); }   // 0x00497773; 0x00497753; 0x00497749

#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQ_Requestor_InitSlot)() = EQ_Requestor_StaticInit;   // 0x00497749; 0x005fb144 (static-init table slot)
#pragma data_seg()
