
// 0x00523f15 EQWorldData::IsNewbieZone
#include "EQWorldData.h"
bool EQWorldData::IsNewbieZone(int z) const   // 0x00523f15
{ return IsFlagSet(z, 2); } // 0x00523ee6
