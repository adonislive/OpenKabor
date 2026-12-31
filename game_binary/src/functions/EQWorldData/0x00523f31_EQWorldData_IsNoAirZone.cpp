
// 0x00523f31 EQWorldData::IsNoAirZone
#include "EQWorldData.h"
bool EQWorldData::IsNoAirZone(int z) const   // 0x00523f31
{ return IsFlagSet(z, 0x4000); } // 0x00523ee6
