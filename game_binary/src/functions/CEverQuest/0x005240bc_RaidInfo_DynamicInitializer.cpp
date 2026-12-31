// 0x005240bc RaidInfo_DynamicInitializer
// The old label and file name were InitializeRaidInfo.
#include "CRaid.h"

extern "C" void __cdecl RaidInfo_DynamicInitializer() {   // 0x005240bc
    g_RaidInfo.CRaid::CRaid(); // 0x0049cf43
}
