// The same code as eqgame 0x00564de0 (functions/PackFS/0x00564de0_PackFileSystems_AtexitDestructor.cpp).
// 0x10082470 PackFileSystems_AtexitDestructor: destroys _pfsMap, the map of open pack files.
#include "PackFSTree.h"

void PackFileSystems_AtexitDestructor() { _pfsMap.DestroyTree(); }   // 0x10082480; 0x10082470; 0x10a4faa0
