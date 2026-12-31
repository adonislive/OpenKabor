#include "CRaid.h"

// 0x005240d2 RaidInfo_AtexitDestructor
// The old file name was SendCommand_thunk. The raid object's exit-time destroy function (RaidInfo_RegisterAtexit 0x005240c6
// registers it with atexit, after RaidInfo_DynamicInitializer 0x005240bc built the object). ~CRaid is empty and shares the lone ret at 0x0043777e: dedefine.txt renames this call to that body.
void RaidInfo_AtexitDestructor() { g_RaidInfo.~CRaid(); }   // 0x005240d2; calls 0x0043777e
