
// 0x005bf210 CParamSTMLbox::GetStreamSize (Mac, MMOBUGS EQClasses.h:3553): CParamControl's size (0x005baba0), a jump to it

#pragma optimize("t", on)



#include "CParamControl.h"
#include "CParamSTMLbox.h"
int CParamSTMLbox::GetStreamSize()   // 0x005bf210
{
    return CParamControl::GetStreamSize(); // 0x005baba0
}
