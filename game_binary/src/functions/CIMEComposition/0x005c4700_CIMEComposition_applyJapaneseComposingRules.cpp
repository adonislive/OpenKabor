extern int g_0x0062c39c;
extern int g_0x0062c3a0;
#include "CIMEComposition.h"

// 0x005c4700 CIMEComposition::applyJapaneseComposingRules(CXStr*) (MMOBUGS EQClasses.h:2343; our earlier name:
// processIMECompositionAttributes): wraps the composition string in braces ("{" + string + "}": operator+ 0x00408195 / 0x00408208),
// then sets the composed range from the IME's attributes (allocateImeCompositionAttributes 0x005c4540): the first target character
// (attribute 1 or 3) and their count, or the caret's place (getCompositionInsertIndex 0x005c45b0) if there is none, after CursorPos + 1
// (the brace); frees the attributes (::operator delete 0x005c63b3); returns 1 for no string, else 0

#include "Interlocked.h"


#include "CXStr.h"

CXStr operator+(const CXStr& lhs, const char* rhs);   // 0x00408208




#pragma optimize("t", on)
int CIMEComposition::applyJapaneseComposingRules(CXStr* compositionStr)   // 0x005c4700
{
    int zero = 0;   // Source shape: the count starts from this zero local
    if (!compositionStr) return 1;

    *compositionStr = ((const char*)&g_0x0062c3a0 + *compositionStr) + (const char*)&g_0x0062c39c;

    int selectionPosition = -1;
    CompAttr* compositionAttributes = allocateImeCompositionAttributes();   // 0x005c4540
    int attributeIndex = 0;
    int attributeCount = zero;
    if (compositionAttributes->len > 0) {
        do {
            char c = ((char*)compositionAttributes->text)[attributeIndex];
            if (c == 1 || c == 3) {
                if (selectionPosition == -1) selectionPosition = attributeIndex;
                attributeCount++;
            }
            attributeIndex++;
        } while (attributeIndex < compositionAttributes->len);
        if (selectionPosition != -1) goto LAB_47e7;
    }
    selectionPosition = getCompositionInsertIndex(); // 0x005c45b0
LAB_47e7:
    int v = CursorPos + 1 + selectionPosition;
    SelStart = v;
    SelEnd = v + attributeCount;
    if (compositionAttributes) {
        ::operator delete(compositionAttributes->text);  // 0x005c63b3
        ::operator delete(compositionAttributes);  // 0x005c63b3
    }
    return 0;
}
#pragma optimize("", on)
