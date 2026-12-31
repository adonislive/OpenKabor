#include "CStmlWnd.h"

// 0x00581160 CStmlWnd::InitializeTextPiece (Mac InitializeTextPiece(SParseVariables*, StackClass<SFontTag>*, unsigned int, StackClass<int>*))
// member function, 4 params

#include "CXStr.h"


#pragma optimize("t", on)

void CStmlWnd::InitializeTextPiece(SParseVariables* vars, StackClass<SFontTag>* fontStack, unsigned int p3, StackClass<int>* linkStack)   // 0x00581160
{
    int tl = (int)vars;   // the parse state's address; its fields by offset below
    int rep = *(int*)(tl + 0x28);
    if (rep != 0) {
        ((CXStr*)((tl + 0x28)))->FreeRep(rep); // 0x00575dc0
    }
    *(int*)(tl + 0x28) = 0;

    int fontStyle = *(int*)fontStack;   // the stack's head
    if (fontStyle == 0) {
        *(int*)(tl + 0x18) = TextColor;
        *(int*)(tl + 0x14) = (int)FontPointer;
    } else {
        *(int*)(tl + 0x18) = *(int*)(fontStyle + 8);
        *(int*)(tl + 0x14) = *(int*)(fontStyle + 4);
    }

    *(int*)(tl + 0x1C) = p3;
    *(int*)(tl + 0x20) = *(int*)(tl + 0x04);

    int linkStyle = *(int*)linkStack;   // the stack's head
    if (linkStyle == 0) {
        *(int*)(tl + 0x2C) = -1;
        *(int*)(tl + 0x30) = 0;
        *(int*)(tl + 0x34) = -1;
    } else {
        *(int*)(tl + 0x2C) = *(int*)(linkStyle + 4);
        *(int*)(tl + 0x30) = 0;
        *(int*)(tl + 0x34) = -1;
    }
}
