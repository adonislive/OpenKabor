// 0x1007dac0 t3dGetNumDPVSObjectsVisible (exported): how many objects the visibility library (dpvs.dll) found visible the last time.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" int __cdecl t3dGetNumDPVSObjectsVisible(void)
{
    return s_iNumDPVSObjectsVisible;
}
