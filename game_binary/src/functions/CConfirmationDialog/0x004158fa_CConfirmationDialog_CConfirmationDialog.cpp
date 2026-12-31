#include "CConfirmationDialog.h"
// 0x004158fa CConfirmationDialog::CConfirmationDialog

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
#include "CStmlWnd.h"


// 0x004158fa CConfirmationDialog::CConfirmationDialog
CConfirmationDialog::CConfirmationDialog(int parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ConfirmationDialogBox"), 0x1c, 0)
{
    CControlTemplate* xml = (CControlTemplate*)SidlPiece;
    Category = -1;
    Unknown150 = 0;
    Timeout = 0;
    Activated = 0;
    if (xml != 0) {
        WindowStyleFlags |= xml->Style;
        CreateChildren();
        YesButton  = (CXWnd*)GetChildItem(CXStr("Yes_Button"));
        NoButton   = (CXWnd*)GetChildItem(CXStr("No_Button"));
        Button   = (CXWnd*)GetChildItem(CXStr("OK_Button"));
        TextOutput = (CStmlWnd*)GetChildItem(CXStr("TextOutput"));
        if (TextOutput != 0) {
            TextOutput->SetSTMLTextWithoutHistory(CXStr("This is some text, dude!"));  // P2.4c-1: original text ; 0x00589010
        }
        SetZLayer(0xc8);
        Init();   // 0x00415a21
    }
}
