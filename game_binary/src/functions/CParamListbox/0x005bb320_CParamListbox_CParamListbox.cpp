// 0x005bb320 CParamListbox::CParamListbox (Mac, MMOBUGS EQClasses.h:3263): ClassIdx 0x16, ClassName "Listbox", OwnerDraw false (the
// CParamControl base, Columns and SavedCursors built first). Its object also gives the deleting dtor 0x005bb420 and
// ArrayClass2<CParamListboxColumn>'s dtor 0x005c16d0 (compiler_generated.txt).
#include "CParamListbox.h"
#pragma optimize("t", on)


// 0x005bb320
CParamListbox::CParamListbox()
{
    ClassIdx = 0x16;
    ClassName = "Listbox";  // 0x00576190; 0x0062b944
    OwnerDraw = false;
}

