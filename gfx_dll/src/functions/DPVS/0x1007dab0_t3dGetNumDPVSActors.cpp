// 0x1007dab0 t3dGetNumDPVSActors (exported): how many actors the visibility library (dpvs.dll) has.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" int __cdecl t3dGetNumDPVSActors(void)
{
    return s_iNumDPVSObjects;
}
