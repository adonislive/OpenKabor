
#include "CInspectWnd.h"
// 0x00420ee0 CInspectWnd_Init
// MMOBUGS's list (EQClasses.h:2417); Mac and PPC don't have it; ours: InitializeInspectWindowData. It clears the target,
// the check time and the 22 item slots. Callers: the constructor CInspectWnd 0x00420e01 and Activate 0x00420efe.
void CInspectWnd::Init()   // 0x00420ee0
{
    TargetEntity = 0;
    NextCheckTime = 0;
    for (int i = 0; i < 88; i++)
        ((char*)Slots)[i] = 0;   // left on purpose: eqgame clears the 22 item pointers as 88 single bytes
}
