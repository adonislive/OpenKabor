#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00575830 static-init thunk: calls its init 0x00575840 (CXStrCriticalSection_DynamicInitializer), then jumps to its register function 0x00575890 (atexit of the
// destroy function 0x005758a0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1a4); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CXStrCriticalSection_DynamicInitializer();   // init 0x00575840 (C linkage, as its file defines it)
void __cdecl CXStrCriticalSection_RegisterAtexit();   // register 0x00575890

// 0x00575830
void __cdecl CXStrCriticalSection_StaticInit() { CXStrCriticalSection_DynamicInitializer(); CXStrCriticalSection_RegisterAtexit(); }   // 0x00575890; 0x00575840; 0x00575830

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXStrCriticalSection_InitSlot)() = CXStrCriticalSection_StaticInit;   // 0x00575830; 0x005fb1a4 (static-init table slot)
#pragma data_seg()
