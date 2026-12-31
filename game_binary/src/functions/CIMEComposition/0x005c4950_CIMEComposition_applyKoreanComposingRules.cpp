#include "CIMEManager.h"
#include "CIMEComposition.h"

// 0x005c4950 CIMEComposition::applyKoreanComposingRules(CXStr*) (MMOBUGS EQClasses.h:2344; our earlier stand-in:
// stub_0x005c4950::processIMECompositionEnd(int*)): the composed range is the whole string from CursorPos; resets the IME state
// (CIMEManager::setInputState 0x005a8d10); returns 1 for no string, else 0



#pragma optimize("t", on)
int CIMEComposition::applyKoreanComposingRules(CXStr* compositionStr)   // 0x005c4950
{
    if (!compositionStr) return 1;
    SelStart = CursorPos;
    int* rep = (int*)compositionStr->rep;
    int len;
    if (rep) {
        len = rep[2];
    } else {
        len = 0;
    }
    SelEnd = CursorPos + len;
    Owner->setInputState(0); // 0x005a8d10
    return 0;
}
#pragma optimize("s", on)
