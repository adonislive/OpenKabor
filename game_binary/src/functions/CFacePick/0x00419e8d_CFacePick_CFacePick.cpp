#include "CFacePick.h"

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00419e8d CFacePick::CFacePick
CFacePick::CFacePick(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("FacePickWindow"), 0, 0)
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        FaceDownButton = (CXWnd*)GetChildItem(CXStr("Face_Down_Button"));
        FaceUpButton = (CXWnd*)GetChildItem(CXStr("Face_Up_Button"));
        HairDownButton = (CXWnd*)GetChildItem(CXStr("Hair_Down_Button"));
        HairUpButton = (CXWnd*)GetChildItem(CXStr("Hair_Up_Button"));
        HairColorDownButton = (CXWnd*)GetChildItem(CXStr("Hair_Color_Down_Button"));
        HairColorUpButton = (CXWnd*)GetChildItem(CXStr("Hair_Color_Up_Button"));
        EyesDownButton = (CXWnd*)GetChildItem(CXStr("Eyes_Down_Button"));
        EyesUpButton = (CXWnd*)GetChildItem(CXStr("Eyes_Up_Button"));
        BeardDownButton = (CXWnd*)GetChildItem(CXStr("Beard_Down_Button"));
        BeardUpButton = (CXWnd*)GetChildItem(CXStr("Beard_Up_Button"));
        BeardColorDownButton = (CXWnd*)GetChildItem(CXStr("Beard_Color_Down_Button"));
        BeardColorUpButton = (CXWnd*)GetChildItem(CXStr("Beard_Color_Up_Button"));
        WodeDownButton = (CXWnd*)GetChildItem(CXStr("Wode_Down_Button"));
        WodeUpButton = (CXWnd*)GetChildItem(CXStr("Wode_Up_Button"));
        RandomButton = (CXWnd*)GetChildItem(CXStr("Random_Button"));
        AcceptButton = (CXWnd*)GetChildItem(CXStr("Accept_Button"));
        CancelButton = (CXWnd*)GetChildItem(CXStr("Cancel_Button"));
        FaceText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Face_Text"));
        HairText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Hair_Text"));
        HairColorText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Hair_Color_Text"));
        EyesText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Eyes_Text"));
        BeardText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Beard_Text"));
        BeardColorText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Beard_Color_Text"));
        WodeText = (CStaticScreenPieceTemplate*)GetSidlPiece(CXStr("Wode_Text"));
        Activated = 0;
        Mode = 0;
        Init();   // 0x0041a1bf
    }
}
