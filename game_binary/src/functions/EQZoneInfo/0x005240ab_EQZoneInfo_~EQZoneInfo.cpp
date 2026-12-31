// 0x005240ab EQZoneInfo::~EQZoneInfo
// It sets the vptr (0x005e8d70) and returns; the call and jump after it are RaidInfo_StaticInit 0x005240b2.


#include "EQZoneInfo.h"
// 0x005240ab
EQZoneInfo::~EQZoneInfo()   // the compiler stores the vtable (0x005e8d70) -- no base, nothing to destroy
{
}
