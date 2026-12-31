// 0x00476f30 static-init thunk of EQ_Main_c_tiEmpty, the CUITextureInfo object at 0x0063b340: calls its init 0x00476f3a, then jumps to its register
// function 0x00476f5a (atexit of the destroy function 0x00476f66). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb140); one file per thunk in address order gives the table's order.
void __cdecl EQ_Main_DynamicInitializer();   // init 0x00476f3a
void __cdecl EQ_Main_RegisterAtexit();   // register 0x00476f5a

// 0x00476f30
void __cdecl EQ_Main_StaticInit() { EQ_Main_DynamicInitializer(); EQ_Main_RegisterAtexit(); }   // 0x00476f5a; 0x00476f3a; 0x00476f30

#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQ_Main_InitSlot)() = EQ_Main_StaticInit;   // 0x00476f30; 0x005fb140 (static-init table slot)
#pragma data_seg()
