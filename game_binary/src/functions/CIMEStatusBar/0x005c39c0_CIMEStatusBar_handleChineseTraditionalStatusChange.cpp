
// 0x005c39c0 CIMEStatusBar::handleChineseTraditionalStatusChange (MMOBUGS EQClasses.h:2396): the same as the simplified one, which
// it calls (handleChineseSimplifiedStatusChange 0x005c3960)
#pragma optimize("t", on)
#include "CIMEStatusBar.h"
void CIMEStatusBar::handleChineseTraditionalStatusChange(unsigned long a)   // 0x005c39c0
{
    handleChineseSimplifiedStatusChange(a);   // 0x005c3960
}
