#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00570860 static-init thunk: calls its init 0x00570870 (DefaultWindowDrawTemplate_DynamicInitializer), then jumps to its register function 0x00570be0 (atexit of the
// destroy function 0x00570bf0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1a0); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl DefaultWindowDrawTemplate_DynamicInitializer();   // init 0x00570870 (C linkage, as its file defines it)
void __cdecl DefaultWindowDrawTemplate_RegisterAtexit();   // register 0x00570be0

// 0x00570860
void __cdecl DefaultWindowDrawTemplate_StaticInit() { DefaultWindowDrawTemplate_DynamicInitializer(); DefaultWindowDrawTemplate_RegisterAtexit(); }   // 0x00570be0; 0x00570870; 0x00570860

#pragma data_seg(".CRT$XCU")
static void (__cdecl *DefaultWindowDrawTemplate_InitSlot)() = DefaultWindowDrawTemplate_StaticInit;   // 0x00570860; 0x005fb1a0 (static-init table slot)
#pragma data_seg()
