
// 0x00523ee6 EQWorldData::IsFlagSet
// MMOBUGS's class list (EQClasses.h:5848); Mac and PPC have no such name. Ours was IsSpecialZone: it tests the zone's Flags for
// the bits passed.
#include "EQWorldData.h"
#include "EQZoneInfo.h"
// Left on purpose (measured): the zone id stays int though Mac and PPC give EQZoneIndex (the enum of EQZoneInfo.h:12).
// With EQWorldData.h including EQZoneInfo.h for it, the link was 0 of 4: no function moved, but about 2,400 references into data
// changed, as measured for the enum in EQWorldData.h. So EQWorldData's zone ids stay int.
bool EQWorldData::IsFlagSet(int z, unsigned long flag) const   // 0x00523ee6
{
    EQZoneInfo* d; if(z <= 0 || z > 1000) d = 0; else d = Zones[z];
    if(!d) return 0;
    if(d->Flags & flag) return 1;
    return 0;
}
