#include "CStmlWnd.h"
// 0x005885b0 CStmlWnd::ActivateLinkFile (Mac, MMOBUGS ActivateLinkFile(SLinkInfo); was ours, LoadPageWithExceptionHandling): loads
// the link's file in its target (LoadPage 0x005889b0)
// Source shape: the link record is one by-value struct (LoadPageArgs_5885b0), as Mac / MMOBUGS pass SLinkInfo; as separate parameters
// the function's exception frame changes
#include "CXStr.h"
#pragma optimize("t", on)
struct LoadPageArgs_5885b0 {
    int u1;
    int u2;
    CXStr text;
    ESTMLTargetValue target;   // the link's target (LoadPage 0x005889b0's)
};
void CStmlWnd::ActivateLinkFile(LoadPageArgs_5885b0 args) {
    LoadPage(args.text, args.target, 0);   // 0x005889b0
}
#pragma optimize("", on)
