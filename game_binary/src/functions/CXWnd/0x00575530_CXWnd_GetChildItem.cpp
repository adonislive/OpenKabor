// 0x00575530 CXWnd::GetChildItem -- PPC GetChildItem(CXStr) const. Was the stand-in CXWnd_gci::GetChildItem.
// Two-pass search:
//   1) direct children: GetXMLData(id), compare name -> return child
//   2) recursive descent: pass name by value, recurse
// SEH frame for CXStr destructor (cookie -1, scope 0x5dc248)
// member function, 1 stack arg (RET 4), EBX/ESI/EDI callee-saved
#include "Interlocked.h"

#include "CXStr.h"
#include "CXWnd.h"
#include "CXMLDataManager.h"
#include "CSidlManager.h"
#include "CParamScreenPiece.h"   // the window's XML data (its ScreenID)




// 0x00575530 CXWnd_GetChildItem
#pragma optimize("t", on)
CXWnd* CXWnd::GetChildItem(CXStr name) const {   // 0x00575530
    CXWnd* child;

    // Pass 1: direct children, match their XML data's ScreenID
    child = GetFirstChildWnd();   // 0x00573d10
    while (child) {
        unsigned int xmlId = child->XMLIndex;
        if (xmlId) {
            CXMLDataManager* xml = &g_pSidlManager->Params;   // 0x00809dbc; the SIDL manager's parameters (taken first, as the original does)
            CParamScreenPiece* data = (CParamScreenPiece*)xml->GetXMLData(
                (int)(xmlId >> 16), (int)(xmlId & 0xffff));
            if (data) {
                if (data->ScreenID == name) {   // 0x00576a70
                    return child;
                }
            }
        }
        child = ((CXWnd*)this)->GetNextChildWnd(child); // 0x00573c60
    }

    // Pass 2: recurse into each child
    child = GetFirstChildWnd();   // 0x00573d10
    while (child) {
        if (child->XMLIndex) {
            CXWnd* found = child->GetChildItem(name);
            if (found) return found;
        }
        child = ((CXWnd*)this)->GetNextChildWnd(child); // 0x00573c60
    }

    return 0;
}
#pragma optimize("", on)
