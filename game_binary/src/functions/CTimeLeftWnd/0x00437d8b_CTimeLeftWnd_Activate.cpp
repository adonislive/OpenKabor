// 0x00437d8b CTimeLeftWnd_Activate
#include "CTimeLeftWnd.h"


#include "CXWnd.h"
void CTimeLeftWnd::Activate() {   // 0x00437d8b
    Active = 1;
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
}
