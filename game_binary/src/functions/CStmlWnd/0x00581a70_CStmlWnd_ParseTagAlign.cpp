
// 0x00581a70 CStmlWnd::ParseTagAlign (Mac ParseTagAlign(CXStr, ESTMLAlign*) const)

#include "CXStr.h"
#pragma optimize("t", on)
#include "CStmlWnd.h"
extern "C" char strings_AQUA[];   // 0x0062aa68 (the block; uses below at offsets into it)
void CStmlWnd::ParseTagAlign(CXStr alignmentStr, ESTMLAlign* alignmentValue) const   // 0x00581a70
{
    if (((CXStr*)(&alignmentStr))->operator==((unsigned char*)("LEFT")))   // 0x00600d30
        *alignmentValue = (ESTMLAlign)1;
    else if (((CXStr*)(&alignmentStr))->operator==((unsigned char*)(strings_AQUA + 124)))   // 0x0062aae4
        *alignmentValue = (ESTMLAlign)2;
    else if (((CXStr*)(&alignmentStr))->operator==((unsigned char*)("RIGHT")))   // 0x00600d1c
        *alignmentValue = (ESTMLAlign)3;
}
#pragma optimize("s", on)
