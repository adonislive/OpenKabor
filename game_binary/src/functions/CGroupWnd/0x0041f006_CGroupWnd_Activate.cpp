#include "CGroupWnd.h"

// 0x0041f006 CGroupWnd_Activate
// push esi; mov esi,ecx; call Init 0x0041f001; mov ecx,esi; call KeyMapUpdated 0x0041f29c; push1;push1; mov ecx,esi; call Show 0x00572310; mov[esi+0x134],1; pop esi; ret
#include "CXWnd.h"
void CGroupWnd::Activate()   // 0x0041f006
{
    Init();   // 0x0041f001
    KeyMapUpdated();   // 0x0041f29c
    Show(1, 1); // 0x00572310
    Activated = 1;
}
