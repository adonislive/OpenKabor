#include "CIMEManager.h"


#include "CIMEComposition.h"
#include "CIMECandidateList.h"
#include "CIMEStatusBar.h"

#pragma optimize("t", on)

// 0x005a8530 CIMEManager::CIMEManager (MMOBUGS, Mac; our earlier stand-in: CIMEMgr2::CIMEMgr2(void*))
CIMEManager::CIMEManager(HWND__* hwndArg)   // 0x005a8530
{
    hwnd = hwndArg;
    imeCtx = 0;
    editCtx = 0;
    imeState = 2;
    editCtx = new CIMEComposition(this);   // 0x005c4110
    listCtx = new CIMECandidateList(this);   // 0x005c3bc0
    compWnd = new CIMEStatusBar(this);   // 0x005c3bc0
    languageID = queryImeLanguage(); // 0x005a8c30
    convMode = queryImeProperties(); // 0x005a8cf0
    turnImeOff(); // 0x005a8b40
}

#pragma optimize("", on)
