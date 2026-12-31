#include "CGroupWnd.h"

// 0x0041f001 CGroupWnd_Init
// MMOBUGS's list's name (EQClasses.h:2166, void Init(void)), by elimination: every other name in that list has a function of
// ours, and Mac and PPC have no CGroupWnd::Init. Ours: the free function CGroupWnd_UpdateButtons, which its caller already
// reached with this in ECX. Its whole body is UpdateButtons 0x0041f06e (a tail jump). Caller: Activate 0x0041f006.
void CGroupWnd::Init() {   // 0x0041f001
    UpdateButtons();   // 0x0041f06e
}
