// 0x005bbd50 CParamButton::CParamButton (Mac, MMOBUGS EQClasses.h:3073): ClassIdx 0x17, ClassName "Button", Style_Checkbox false (the
// CParamControl base and the members built first). Its object also makes a copy of the deleting dtor 0x00598e70, a fold line
// (compiler_generated.txt; the link keeps the dtor file's).
#include "CParamButton.h"
#pragma optimize("t", on)

// 0x005bbd50
CParamButton::CParamButton()
{
    ClassIdx = 0x17;
    ClassName = "Button";  // 0x00576190; 0x0062b93c
    Style_Checkbox = false;
}

