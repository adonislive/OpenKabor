
// 0x00586bc0 CStmlReport::GetReport (MMOBUGS GetReport() const), written on CStmlWnd as GetSTMLText(int**) (the reason is on its
// declaration, CStmlWnd.h): hands out the report's text, the CXStr at +0x8, its reference count raised, through the out pointer. Not
// CStmlWnd::GetSTMLText, which is 0x00414cad: its only caller, OnProcessFrame 0x00586a80, calls it on PendingPage, the report.
#include "Interlocked.h"
#pragma optimize("t", on)
#include "CStmlWnd.h"
// Left on purpose: this is the pending report object's method (the reason is on its declaration, include/CStmlWnd.h), so its this is the
// report, not a window: the report's text (the CXStr rep at +0x8) is read through StmlReport_bc0 (vtable, +0x04, text), not as a CXWnd field.
struct StmlReport_bc0 { void* vtbl; int pad04; int* text; };   // pad04: not read here
int* CStmlWnd::GetSTMLText(int** out)   // 0x00586bc0
{
    int* rep = ((StmlReport_bc0*)this)->text;
    struct { int zero; int* volatile vp; } L;
    INTERLOCKED_ZERO_INIT(L.zero);
    if (rep) {
        L.vp = rep;
        INTERLOCKED_INCREMENT(L.vp, L.zero);
    }
    *out = ((StmlReport_bc0*)this)->text;
    return (int*)out;
}
#pragma optimize("", on)
