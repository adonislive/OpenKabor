
// 0x00588570 SLinkInfo::SLinkInfo(const SLinkInfo&) (MMOBUGS; was ours, CopyStmlPageData): the link record's copy: its type, param,
// text (its reference count raised) and last field
#include "Interlocked.h"
#pragma optimize("t", on)
struct SLinkInfo {   // the 0x10 B link record (this folder's name; ArrayClass2<SLinkInfo> holds them); a CXStr rep at +8
    int f0;
    int f4;
    int* rep;
    int fC;
    SLinkInfo(const SLinkInfo& src);
};
#include "CStmlWnd.h"
// 0x00588570
SLinkInfo::SLinkInfo(const SLinkInfo& src)   // 0x00588570 (was declared as CStmlWnd::CopyStmlPageData(void*), on a view of this)
{
    f0 = src.f0;
    f4 = src.f4;
    int* r = src.rep;
    if (r) {
        int* volatile vp = r;
        int zero;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = src.rep;
    fC = src.fC;
}
// The page-data copy as the copy constructor its callers construct with (ActivateLink 0x00588410 PageData_588410,
// SetSTMLText 0x00588e50 StmlPageEntry_0x588fa0) -- the same code (returns this); fold lines
struct PageData_588410 {
    int f0;
    int f4;
    int* rep;
    int fC;
    PageData_588410(const PageData_588410& src);
};
PageData_588410::PageData_588410(const PageData_588410& src)
{
    f0 = src.f0;
    f4 = src.f4;
    int* r = src.rep;
    if (r) {
        int* volatile vp = r;
        int zero;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = src.rep;
    fC = src.fC;
}
struct StmlPageEntry_0x588fa0 {
    int f0;
    int f4;
    int* rep;
    int fC;
    StmlPageEntry_0x588fa0(const StmlPageEntry_0x588fa0& src);
};
StmlPageEntry_0x588fa0::StmlPageEntry_0x588fa0(const StmlPageEntry_0x588fa0& src)
{
    f0 = src.f0;
    f4 = src.f4;
    int* r = src.rep;
    if (r) {
        int* volatile vp = r;
        int zero;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = src.rep;
    fC = src.fC;
}
#pragma optimize("", on)
