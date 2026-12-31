// 0x005240b2 RaidInfo_StaticInit
// The old file name was EQZoneInfo_dtor_thunk. The static-init thunk: calls its init RaidInfo_DynamicInitializer 0x005240bc, then jumps to its register function 0x005240c6 (atexit of the
// destroy function 0x005240d2). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb178); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl RaidInfo_DynamicInitializer();   // init 0x005240bc (C linkage, as its file defines it)
void __cdecl RaidInfo_RegisterAtexit();   // register 0x005240c6

// 0x005240b2
void __cdecl RaidInfo_StaticInit() { RaidInfo_DynamicInitializer(); RaidInfo_RegisterAtexit(); }   // 0x005240c6; 0x005240bc; 0x005240b2

void __cdecl CEverQuest_StaticInit();   // thunk 0x0052af18: eqgame's static-init table lists its slot 0x005fb174 before this file's own
#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEverQuest_InitSlot)() = CEverQuest_StaticInit;   // 0x005fb174 (static-init table slot, moved here from CEverQuest/0x0052af18_CEverQuest_StaticInit.cpp)
static void (__cdecl *RaidInfo_InitSlot)() = RaidInfo_StaticInit;   // 0x005240b2; 0x005fb178 (static-init table slot)
#pragma data_seg()
