#include "CIMEComposition.h"

// 0x005c4170 CIMEComposition::~CIMEComposition() (MMOBUGS EQClasses.h:2331, Mac; our earlier name: IMECompositionCleanup): clears
// the edit window; the compiler then frees Text (~CXStr, inline: CXStr::FreeRep 0x00575dc0)
#include "CXStr.h"
#pragma optimize("t", on)
CIMEComposition::~CIMEComposition()   // 0x005c4170
{
    EditWnd = 0;
}
#pragma optimize("", on)
