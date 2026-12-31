#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005bf740 CParamPage::CParamPage (Mac, MMOBUGS EQClasses.h:3294): CParamControl's constructor (0x005bab20), TabTextColor's and
// TabTextActiveColor's (CParamRGB 0x005b2670); then class index 32, the name "Page", TabIcon and TabIconActive 0, and Pieces fresh
// (ArrayClass2<int>::Assure 0x005706f0). Its object also gives the dtor
// 0x005bf8c0 and the deleting dtor 0x005bf8a0 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "ArrayClass2.h"
#include "CParamPage.h"


// 0x005bf740
CParamPage::CParamPage()
{
    ClassIdx = 0x20;
    ClassName = "Page";  // 0x0062b8ec
    TabIcon = 0;
    TabIconActive = 0;
    Pieces = ArrayClass2<int>(1);   // a fresh array: Assure(0) and the count cleared (the inline operator=)
}

