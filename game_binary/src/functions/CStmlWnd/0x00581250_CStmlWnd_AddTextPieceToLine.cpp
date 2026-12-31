struct StyledTextArray_a840 { void resizeTextLayoutStateArray(int n); };   // 0x0058a840; definer's declaration (?resizeTextLayoutStateArray@StyledTextArray_a840@@QAEXH@Z)
// 0x00581250 CStmlWnd::AddTextPieceToLine (Mac / MMOBUGS AddTextPieceToLine(SParseVariables*))
// member function, 1 stack arg (textLayout ptr)

#include "CXStr.h"

struct LayoutSnapshot_sv {
    int m00;     // 0
    int m04;     // 4
    int m08;     // 8
    int m0c;     // C
    int m10;     // 10
    CXStr m14; // 14
    int m18;     // 18
    int m1c;     // 1C
    int m20;     // 20
    int m24;     // 24
};

#include "ArrayClass.h"

struct TextLayout_sv {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    CXStr m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    ArrayClass<LayoutSnapshot_sv> m3c;  // +3C the line's elements (0x28 each)
};

#pragma optimize("t", on)
#include "CStmlWnd.h"
void CStmlWnd::AddTextPieceToLine(SParseVariables* textLayout)   // 0x00581250
{
    int save = ((TextLayout_sv*)textLayout)->m04;
    ArrayClass<LayoutSnapshot_sv>* m3c_ptr = &((TextLayout_sv*)textLayout)->m3c;
    ((TextLayout_sv*)textLayout)->m24 = save;
    int oldSize = m3c_ptr->count;
    if (oldSize < 0) return;
    int newSize = oldSize + 1;
    ((StyledTextArray_a840*)(m3c_ptr))->resizeTextLayoutStateArray(newSize);   // 0x0058a840
    if (m3c_ptr->data) m3c_ptr->count = newSize;
    if (!m3c_ptr->data) return;
    LayoutSnapshot_sv* slot = &m3c_ptr->data[oldSize];
    slot->m00 = ((TextLayout_sv*)textLayout)->m14;
    slot->m04 = ((TextLayout_sv*)textLayout)->m18;
    slot->m08 = ((TextLayout_sv*)textLayout)->m1c;
    slot->m0c = ((TextLayout_sv*)textLayout)->m20;
    slot->m10 = ((TextLayout_sv*)textLayout)->m24;
    ((CXStr*)(&slot->m14))->operator=(*(CXStr*)(&((TextLayout_sv*)textLayout)->m28)); // 0x00576140
    slot->m18 = ((TextLayout_sv*)textLayout)->m2c;
    slot->m1c = ((TextLayout_sv*)textLayout)->m30;
    slot->m20 = ((TextLayout_sv*)textLayout)->m34;
    slot->m24 = ((TextLayout_sv*)textLayout)->m38;
}
#pragma optimize("", on)
