// CTAFrameDraw::GetName (0x00598730) -- a copy of the name
// (MMOBUGS EQClasses.h:4444 GetName() const)
#pragma optimize("t", on)
#include "CTAFrameDraw.h"

CXStr CTAFrameDraw::GetName() const   // 0x00598730
{
    return Name;
}
