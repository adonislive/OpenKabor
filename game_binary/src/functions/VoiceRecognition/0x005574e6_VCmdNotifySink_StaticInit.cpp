// 0x005574e6 static-init thunk: calls its init 0x005574f0 (VCmdNotifySink_DynamicInitializer), then jumps to its register function 0x005574fa
// (atexit of the destroy function 0x00557506). The table entry below is its slot in the static-init table (.CRT$XCU,
// eqgame 0x005fb180); one file per thunk in address order gives the table's order.
void __cdecl VCmdNotifySink_DynamicInitializer();   // init 0x005574f0
void __cdecl VCmdNotifySink_RegisterAtexit();   // register 0x005574fa

// 0x005574e6 VCmdNotifySink_StaticInit
void __cdecl VCmdNotifySink_StaticInit() { VCmdNotifySink_DynamicInitializer(); VCmdNotifySink_RegisterAtexit(); }   // 0x005574f0; 0x005574fa; 0x005574e6

#pragma data_seg(".CRT$XCU")
static void (__cdecl *VCmdNotifySink_InitSlot)() = VCmdNotifySink_StaticInit;   // 0x005574e6; 0x005fb180 (static-init table slot)
#pragma data_seg()
