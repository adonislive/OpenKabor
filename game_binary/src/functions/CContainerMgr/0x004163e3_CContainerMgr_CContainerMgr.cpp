#include "CDisplay.h"

// 0x004163e3 CContainerMgr_CContainerMgr
// The constructor: Mac (__ZN13CContainerMgrC1Ev), PPC (__ct__13CContainerMgrFv) and MMOBUGS's list (EQClasses.h:1321);
// ours named it InitializeContainerManager.


#include "CContainerMgr.h"
// The compiler stores the vtable (0x005e491c).
// 0x004163e3
CContainerMgr::CContainerMgr()
{
    for (int j = 0; j < 17; j++) pPCContainers[j] = 0;
    WorldContainer = 0;
    CDisplay* disp = g_pDisplay;
    LastCheckTime = disp->GameTimeMs;
}
