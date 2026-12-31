
// 0x0041c1ff CXStr_Right (PPC Right__5CXStrCFi and MMOBUGS's list EQClasses.h:380, both Right(int) const; Mac has no CXStr::Right; ours: CopyStringSubset)

struct CXStrRep_csz {
    int field0;
    int field4;
    int length;
};

struct CXStr_t_41c1ff {   // this function's inline length accessor
    CXStrRep_csz* rep;
    inline int GetLength() {
        return rep ? rep->length : 0;
    }
};
#include "CXStr.h"

#pragma optimize("gtsyp", off)
#pragma optimize("gs", on)
CXStr CXStr::Right(int startIdx) {   // 0x0041c1ff
    if (startIdx >= ((CXStr_t_41c1ff*)this)->GetLength())
        return Copy(0, 0xFFFF);
    return Copy(((CXStr_t_41c1ff*)this)->GetLength() - startIdx, 0xFFFF);
}
#pragma optimize("", on)
