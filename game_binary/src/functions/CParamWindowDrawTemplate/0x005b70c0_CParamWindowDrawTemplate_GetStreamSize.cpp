#include "CParamClass.h"

// 0x005b70c0 CParamWindowDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3630): CParamClass's size (0x005b25a0) + 4 (Background)
// + the sizes of the seven member templates (VSBTemplate, HSBTemplate, CloseBox, MinimizeBox, TileBox, Border, Titlebar)

#pragma optimize("t", on)



#include "CParamWindowDrawTemplate.h"
int CParamWindowDrawTemplate::GetStreamSize()   // 0x005b70c0
{
    int size = CParamClass::GetStreamSize(); // 0x005b25a0
    size += 4;
    size += VSBTemplate.GetStreamSize();
    size += HSBTemplate.GetStreamSize();
    size += CloseBox.GetStreamSize();
    size += MinimizeBox.GetStreamSize();
    size += TileBox.GetStreamSize();
    size += Border.GetStreamSize();
    size += Titlebar.GetStreamSize();
    return size;
}
