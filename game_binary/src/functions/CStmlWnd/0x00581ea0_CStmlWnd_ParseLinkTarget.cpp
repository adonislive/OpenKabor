

// 0x00581ea0 CStmlWnd::ParseLinkTarget (Mac ParseLinkTarget(CXStr, ESTMLTargetValue*) const)
#include "CXStr.h"
#pragma optimize("t", on)
#include "CStmlWnd.h"
extern "C" char strings_BLANK[];   // 0x0062ab08
void CStmlWnd::ParseLinkTarget(CXStr targetStr, ESTMLTargetValue* isBlankTarget) const   // 0x00581ea0
{
    if (((CXStr*)(&targetStr))->operator==((unsigned char*)(strings_BLANK + 8)))   // 0x0062ab10
        *isBlankTarget = (ESTMLTargetValue)0;
    else if (((CXStr*)(&targetStr))->operator==((unsigned char*)(strings_BLANK)))   // 0x0062ab08
        *isBlankTarget = (ESTMLTargetValue)1;
}
#pragma optimize("s", on)
