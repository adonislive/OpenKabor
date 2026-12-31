
// 0x00523f23 EQWorldData::IsNoBindZone
#include "EQWorldData.h"
bool EQWorldData::IsNoBindZone(int z) const   // 0x00523f23
{ return IsFlagSet(z, 0x20); } // 0x00523ee6
