#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x005825b0 GetNextChar
// member function, 2 stack params (int* pos, CXStr str), returns unsigned short
// SEH inline, calls GetThisChar then FreeRep
#include "Interlocked.h"
#pragma optimize("t", on)


struct CXStr_5b {
    int* rep;
    CXStr_5b(const CXStr_5b& o) {
        int* r = o.rep;
        if (r) {
            int zero;
            int* volatile vp = r;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = o.rep;
    }
    ~CXStr_5b() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); } // 0x00575dc0
};


#include "CStmlWnd.h"
unsigned short CStmlWnd::GetNextChar(int* pos, CXStr str)   // 0x005825b0
{
    (*pos)++;
    return GetThisChar(*pos, *(CXStr*)&((*(CXStr_5b*)&str))); // 0x00582640
}
