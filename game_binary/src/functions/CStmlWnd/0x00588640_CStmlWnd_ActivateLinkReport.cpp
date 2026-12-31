#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x00588640 CStmlWnd::ActivateLinkReport (Mac, MMOBUGS ActivateLinkReport(SLinkInfo, bool)): starts a report from the link's text
// (CStmlReport_CreateReport 0x005abac0) as the pending page, in this window (displayMode 0) or a new CStmlWnd 0x00580dd0 (displayMode 1,
// shown), and empties that window's text (SetSTMLText 0x00588e50, with a type 5 link record, added to the history unless noHistory is
// set); OnProcessFrame 0x00586a80 puts the report's text in once it is done
// Source shape: PageData_pr's constructor holds a test that never throws (f4 is -1), which gives text its own unwind entry at no cost, as
// eqgame numbers it
#include "Interlocked.h"
#pragma optimize("t", on)
void g_throw();
#include "CXWnd.h"
#include "CStmlWnd.h"
struct PageData_pr {
    int f0; volatile int f4; CXStr text; int fC;
    PageData_pr() : f4(-1) { if (text.rep) g_throw(); }
};
struct PageReqArgs_pr { int u1; int u2; CXStr text; int displayMode; };
int CStmlReport_CreateReport(CXStr s);   // 0x005abac0
void CStmlWnd::ActivateLinkReport(PageReqArgs_pr args, bool noHistory)   // 0x00588640
{
    PageData_pr pageData;
    pageData.fC = 0;
    pageData.f0 = 5;
    pageData.text = args.text;
    if (args.displayMode == 0) {
        PendingPage = (void*)CStmlReport_CreateReport(args.text);   // 0x005abac0
        SetSTMLText(CXStr(), noHistory == 0, (SLinkInfo*)&pageData); // 0x00588e50
    } else if (args.displayMode == 1) {
    CStmlWnd* w = new CStmlWnd((CXWnd*)this, 0, CXRect(0x64, 0x64, 0x12c, 0x12c));   // 0x00580dd0 (the header class CStmlWnd and its ctor, masked-bytes work: was the local stub CStmlWnd_st; before that was new CStmlWnd_pr(this, 0, CXRect_pr(..)))
        w->PendingPage = (void*)CStmlReport_CreateReport(args.text);   // 0x005abac0
        w->SetSTMLText(CXStr(), noHistory == 0, (SLinkInfo*)&pageData); // 0x00588e50
        w->WindowStyleFlags = 0x24d;
        w->Show(1, 1); // 0x00572310
    }
}
#pragma optimize("", on)
