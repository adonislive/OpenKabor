extern int g_0x0062c39c;
extern int g_0x0062c3a0;
#include "CIMEComposition.h"

// 0x005c4830 CIMEComposition::applyChineseComposingRules(CXStr*) (MMOBUGS EQClasses.h:2342; our earlier name:
// processIMECompositionSelection): wraps the composition string in braces (operator+ 0x00408195 / 0x00408208), then sets the
// composed range from the caret's place (getCompositionInsertIndex 0x005c45b0) over the target characters that follow it (attribute
// 1: allocateImeCompositionAttributes 0x005c4540), after CursorPos + 1 (the brace); frees the attributes (::operator delete
// 0x005c63b3); returns 1 for no string, else 0
// Source shape: the attribute loop tests at the top (a plain while).

#include "Interlocked.h"


#include "CXStr.h"

CXStr operator+(const CXStr& lhs, const char* rhs);




#pragma optimize("t", on)
int CIMEComposition::applyChineseComposingRules(CXStr* compositionStr)   // 0x005c4830
{
    int zero = 0;   // Source shape: the count starts from this zero local
    if (!compositionStr) return 1;

    *compositionStr = ((const char*)&g_0x0062c3a0 + *compositionStr) + (const char*)&g_0x0062c39c;

    int len = getCompositionInsertIndex(); // 0x005c45b0
    CompAttr* compositionData = allocateImeCompositionAttributes();   // 0x005c4540
    int count = zero;
    int i = len;
    while (i < compositionData->len) {
        if (((char*)compositionData->text)[i] != 1) break;
        count++;
        i++;
    }
    int v = CursorPos + 1 + len;
    SelStart = v;
    SelEnd = v + count;
    if (compositionData) {
        ::operator delete(compositionData->text);  // 0x005c63b3
        ::operator delete(compositionData);  // 0x005c63b3
    }
    return 0;
}
#pragma optimize("", on)
