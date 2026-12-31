#include "CStmlWnd.h"

// 0x00588620 CStmlWnd::ActivateLinkMessageId (Mac, MMOBUGS ActivateLinkMessageId(SLinkInfo); was ours, ReleaseStringReference): does
// nothing but destroy its by-value link record (its text)

#pragma optimize("t", on)

#include "CXStr.h"
struct CXStr_rel {
    int rep;
};


void CStmlWnd::ActivateLinkMessageId(int a, int b, CXStr_rel str, int d)
{
    if (str.rep) {
        ((CXStr*)(&str))->FreeRep(str.rep); // 0x00575dc0
    }
}
