#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005c09c0 CParamScreen::CParamScreen (Mac, MMOBUGS EQClasses.h:3341): CParamControl's constructor (0x005bab20), then class index 34,
// the name "Screen", the four style flags false, and Pieces fresh (ArrayClass2<int>::Assure 0x005706f0). Its object also gives the dtor
// 0x00598e90 and the deleting dtor 0x00599020 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "ArrayClass2.h"
#include "CParamScreen.h"

// 0x005c09c0
CParamScreen::CParamScreen()
{
    ClassIdx = 0x22;
    ClassName = "Screen";  // 0x00576190; 0x0062b8dc
    Style_Titlebar = false;
    Style_Closebox = false;
    Style_Minimizebox = false;
    Style_Sizable = false;
    Pieces = ArrayClass2<int>(1);   // a fresh array: Assure(0) and the count cleared (the inline operator=)
}

