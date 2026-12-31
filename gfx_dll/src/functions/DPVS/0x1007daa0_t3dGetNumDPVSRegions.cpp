// 0x1007daa0 t3dGetNumDPVSRegions (exported): how many regions the visibility library (dpvs.dll) has.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" int __cdecl t3dGetNumDPVSRegions(void)
{
    return s_iNumDPVSObjectsR;
}
