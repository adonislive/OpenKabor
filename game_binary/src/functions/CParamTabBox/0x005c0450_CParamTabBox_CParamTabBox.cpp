// 0x005c0450 CParamTabBox::CParamTabBox (Mac, MMOBUGS EQClasses.h:3579): CParamControl's constructor (0x005bab20), then class index
// 33, the name "TabBox", TabBorderTemplate and PageBorderTemplate 0, and Pages fresh (ArrayClass2<int>::Assure 0x005706f0). Its object
// also gives the deleting dtor 0x005c0540 (compiler_generated.txt)
#include "ArrayClass2.h"
#include "CParamTabBox.h"
#pragma optimize("t", on)

// 0x005c0450
CParamTabBox::CParamTabBox()
{
    ClassIdx = 0x21;
    ClassName = "TabBox";  // 0x00576190; 0x0062b8e4
    TabBorderTemplate = 0;
    PageBorderTemplate = 0;
    Pages = ArrayClass2<int>(1);   // a fresh array: Assure(0) and the count cleared (the inline operator=)
}

