
// 0x00582360 CStmlWnd::ResetLinesStructure (no source names this function)
struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)
    char pad[0x28];
    ~StyledTextElement_2d0();
};
#include "ArrayClass.h"
struct stub_destroyStyledTextElementsArray {   // the text line (0x1c) under its dtor's link name (??1stub_destroyStyledTextElementsArray@@QAE@XZ, 0x00589460)
    ArrayClass<StyledTextElement_2d0> Elements;   // +0x00  the line's elements (0x28 each)
    int f10;                                      // +0x10
    int f14;                                      // +0x14
    int f18;                                      // +0x18
    ~stub_destroyStyledTextElementsArray();
};


#pragma optimize("gty", on)

// 0x00589460's body inline here, its out-of-line copy made where written ("t" as the
// definer); the ordinary definer STextLine/0x00589460 retired
inline stub_destroyStyledTextElementsArray::~stub_destroyStyledTextElementsArray()   // 0x00589460
{
    // Elements' ~ArrayClass runs inline here: ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
}

#include "CStmlWnd.h"
void CStmlWnd::ResetLinesStructure(void* data)   // 0x00582360
{
    int i;
    ArrayClass2<stub_destroyStyledTextElementsArray>* lines = (ArrayClass2<stub_destroyStyledTextElementsArray>*)data;   // the lines

    for (i = 0; i < lines->Count; i++) {
        stub_destroyStyledTextElementsArray* line = &lines->Pages[i >> lines->PageShift][i & lines->PageMask];
        StyledTextElement_2d0* arr = line->Elements.data;
        delete[] arr;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        line->Elements.data = 0;
        line->Elements.alloc = 0;
        line->Elements.count = 0;
    }

    for (i = 0; i < lines->PageCount; i++) {
        delete[] lines->Pages[i];   // ??_M 0x005c64b0 + ~stub_destroyStyledTextElementsArray 0x00589460 + operator delete 0x005c63b3
    }

    ::operator delete(lines->Pages);  // 0x005c63b3
    lines->Pages = 0;
    lines->PageCount = 0;
    lines->Count = 0;
}
