#include "CXMLSOMDocumentBase.h"
// 0x0058d2b0 CXMLSOMDocumentBase::SetValue (Mac, MMOBUGS bool SetValue(CXStr, int)): the int as text (CXStr's constructor
// 0x005760a0), then SetValue(CXStr, CXStr) 0x0058d0e0
// Source shape: eqgame calls the out-of-line copy 0x0040221d for propertyName with no exception-state change
// around it: the compiler already knew that copy cannot throw, because an earlier function of the same
// source file had compiled it out of line. tu_context_0058d2b0 below stands in for that earlier function
// (measured: without it +4 B of exception-state code; with it the bytes match). In a merged
// source file the real preceding function plays this part and the stand-in goes.
#include "Interlocked.h"
#pragma optimize("t", on)
#include "CXStr.h"
#pragma inline_depth(0)
void tu_context_0058d2b0(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see above)
#pragma inline_depth()
bool CXMLSOMDocumentBase::SetValue(CXStr propertyName, int intValue)   // 0x0058d2b0
{
    CXStr s(intValue, 0, 0x20);
    return SetValue(propertyName, s);   // 0x0058d0e0
}
#pragma optimize("", on)
