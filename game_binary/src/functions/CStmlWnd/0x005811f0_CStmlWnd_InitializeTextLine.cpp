// 0x005811f0 CStmlWnd::InitializeTextLine (MMOBUGS InitializeTextLine(SParseVariables*, int)): the zeros come from an inlined array-holder destructor

//   -> the compiler's own ??_M + ~StyledTextElement_2d0 (0x00584200) + operator delete through delete[] below
struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
    char pad[0x28];
    ~StyledTextElement_2d0();
};

#include "ArrayClass.h"
typedef ArrayClass<StyledTextElement_2d0> LineElements_SW;   // the text line's elements (ArrayClass.h; its inline dtor is this function's body)

struct TextLayout_SW {
    char pad0[8];
    int field8;            // +0x08
    char pad_c[0x3c - 0xc];
    LineElements_SW arr;   // +0x3c
    int field4c;           // +0x4c
    int field50;           // +0x50
    int field54;           // +0x54
};

#pragma optimize("t", on)
#include "CStmlWnd.h"
void CStmlWnd::InitializeTextLine(SParseVariables* textLayout, int currentPosition)   // 0x005811f0
{
    TextLayout_SW* t = (TextLayout_SW*)textLayout;
    t->arr.~LineElements_SW();
    t->field54 = currentPosition;
    t->field4c = t->field8;
    t->field50 = t->field8;
}
#pragma optimize("", on)
