// 0x005bf280 CParamCombobox::CParamCombobox (Mac, MMOBUGS EQClasses.h:3121): CParamControl's constructor (0x005bab20), then class
// index 31, the name "Combobox", and Button and ListHeight 0 (Choices is constructed too). Its object also gives the deleting dtor
// 0x005bf340 (compiler_generated.txt)
#include "CParamCombobox.h"
#pragma optimize("t", on)

// 0x005bf280
CParamCombobox::CParamCombobox()
{
    ClassIdx = 0x1f;
    ClassName = "Combobox";  // 0x0062b8f4
    Button = 0;
    ListHeight = 0;
}

