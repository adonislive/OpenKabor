#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a8db0 static-init thunk of g_strTraceMessage (0x0080a0cc, Mac's Error.cpp; TRACE_MESSAGE 0x005a8e00 and WARNING_MESSAGE 0x005a8e40 add to it): calls its init 0x005a8dc0, then jumps to its register function 0x005a8dd0 (atexit of the
// destroy function 0x005a8de0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb22c); one
// file per thunk in address order gives the table's order.
void __cdecl strTraceMessage_DynamicInitializer();   // init 0x005a8dc0
void __cdecl strTraceMessage_RegisterAtexit();   // register 0x005a8dd0

// 0x005a8db0
void __cdecl strTraceMessage_StaticInit() { strTraceMessage_DynamicInitializer(); strTraceMessage_RegisterAtexit(); }   // 0x005a8dd0; 0x005a8dc0; 0x005a8db0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *strTraceMessage_InitSlot)() = strTraceMessage_StaticInit;   // 0x005a8db0; 0x005fb22c (static-init table slot)
#pragma data_seg()
