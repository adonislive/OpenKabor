// 0x1007e960 t3dDPVSSetResetFlag: 1: the next region that is added begins by giving up what there is (t3dDPVSAddRegion
// 0x1007edf0); 0: it does not. world is not used. The name is as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void __cdecl t3dDPVSSetResetFlag(T3D_WORLD* world, int reset)
{
    s_bResetData = reset;
}
