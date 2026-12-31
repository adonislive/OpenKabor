/* 0x10040ff0 _t3dClearDeferred2DPrims: nothing waits any more. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void _t3dClearDeferred2DPrims(void)
{
    s_iNumDeferred2DItems = 0;
    s_iNumD3DVerts = 0;
}
