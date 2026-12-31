#include "CXWnd.h"
// 0x00402306 CXWnd::OnMinimizeBox -- vtable slot 38 (Mac OnMinimizeBox()): Minimize(!IsMinimized). Was the stand-in
// stub_0x00402306::g_0x00402306.
//   CMP byte ptr [ECX+0x52], 0 / SETE AL / PUSH EAX / CALL Minimize 0x00573b30 / RET

void CXWnd::OnMinimizeBox()   // 0x00402306
{
    Minimize(IsMinimized == 0); // 0x00573b30
}
