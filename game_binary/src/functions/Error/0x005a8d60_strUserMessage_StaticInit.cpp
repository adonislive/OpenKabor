#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a8d60 static-init thunk of g_strUserMessage (0x0080a0d0, Mac's Error.cpp): calls its init 0x005a8d70, then jumps to its register function 0x005a8d80 (atexit of the
// destroy function 0x005a8d90). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb228); one
// file per thunk in address order gives the table's order.
void __cdecl strUserMessage_DynamicInitializer();   // init 0x005a8d70
void __cdecl strUserMessage_RegisterAtexit();   // register 0x005a8d80

// 0x005a8d60
void __cdecl strUserMessage_StaticInit() { strUserMessage_DynamicInitializer(); strUserMessage_RegisterAtexit(); }   // 0x005a8d80; 0x005a8d70; 0x005a8d60

#pragma data_seg(".CRT$XCU")
static void (__cdecl *strUserMessage_InitSlot)() = strUserMessage_StaticInit;   // 0x005a8d60; 0x005fb228 (static-init table slot)
#pragma data_seg()
