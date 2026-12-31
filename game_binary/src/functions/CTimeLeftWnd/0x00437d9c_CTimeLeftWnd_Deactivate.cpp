// 0x00437d9c CTimeLeftWnd_Deactivate
#include "CTimeLeftWnd.h"


#include "CXWnd.h"
// 0x00437d9c
void CTimeLeftWnd::Deactivate() {   // 0x00437d9c, vtable slot 34
    Active &= 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}
