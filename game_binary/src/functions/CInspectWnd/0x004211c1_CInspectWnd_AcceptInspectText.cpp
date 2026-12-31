#include "EQPlayer.h"
#include "EQMisc.h"   // g_Feedback / g_InspectMessage
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy (the real C runtime header)
#include "CInspectWnd.h"

// 0x004211c1 CInspectWnd_AcceptInspectText

#include "CXStr.h"


#include "CEverQuest.h"
#include "CEditWnd.h"


void CInspectWnd::AcceptInspectText()   // 0x004211c1
{
    if (TargetEntity == g_pSelf && Edit) {
        strcpy(g_InspectMessage, Edit->GetWindowTextA());  // 0x007F69FA; 0x005c63c0; 0x00577e80
        g_pEverQuest->saveCustom(); // 0x00548348
    }
}
