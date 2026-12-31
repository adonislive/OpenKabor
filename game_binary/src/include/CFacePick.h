// CFacePick.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00419e8d calls the CSidlScreenWnd ctor); `new 0x1a8`; vtable 0x005e4e4c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CFACEPICK_H
#define CFACEPICK_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CStaticScreenPieceTemplate;
class CFacePick : public CSidlScreenWnd {   // vtable 0x005e4e4c
public:
    CFacePick(int* parent);
    void Init();                                                              // 0x0041a1bf (Mac's, PPC's and MMOBUGS's list's name; ours: SetDefaultFacialFeaturesByFace. Not a base virtual)
    void ShowButtonGroup(int featureIndex, bool isVisible);                   // 0x0041a2c6 (MMOBUGS's list's name and type; ours: ShowFacialFeatureUI(int, int). Row i's down / up buttons shown, its text piece's AutoDraw (+0x60) set)
    void SetFaceSelectionsFromPlayer();                                       // 0x0041a84c
    void CycleThroughFHEB(int, int);                                          // 0x0041a8d0
    void Activate();                                                          // 0x0041a316 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0041a3e6 (override of CXWnd::Deactivate)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041a4b0 (override of CSidlScreenWnd::WndNotification; vtable +0x84)
    virtual int OnProcessFrame();                                             // 0x0041a484 (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;             // +0x134  our local name m_active; 2 reads, 3 writes: CFacePick, Activate
    char          Unknown135[0x3];       // +0x135  no access found
    CXWnd*        RandomButton;          // +0x138  GetChildItem("Random_Button")
    CXWnd*        AcceptButton;          // +0x13C  GetChildItem("Accept_Button")
    CXWnd*        CancelButton;          // +0x140  GetChildItem("Cancel_Button")
    union {   // +0x144 the seven feature rows' down buttons: ShowButtonGroup 0x0041a2c6 and WndNotification 0x0041a4b0 index them, the ctor 0x00419e8d names them
        CXWnd* DownButton[7];
        struct {
        CXWnd*        FaceDownButton;        // +0x144  GetChildItem("Face_Down_Button")
        CXWnd*        HairDownButton;        // +0x148  GetChildItem("Hair_Down_Button")
        CXWnd*        HairColorDownButton;   // +0x14C  GetChildItem("Hair_Color_Down_Button")
        CXWnd*        EyesDownButton;        // +0x150  GetChildItem("Eyes_Down_Button")
        CXWnd*        BeardDownButton;       // +0x154  GetChildItem("Beard_Down_Button")
        CXWnd*        BeardColorDownButton;  // +0x158  GetChildItem("Beard_Color_Down_Button")
        CXWnd*        WodeDownButton;        // +0x15C  GetChildItem("Wode_Down_Button")
        };
    };
    union {   // +0x160 the seven rows' up buttons, indexed and named as DownButton
        CXWnd* UpButton[7];
        struct {
        CXWnd*        FaceUpButton;          // +0x160  GetChildItem("Face_Up_Button")
        CXWnd*        HairUpButton;          // +0x164  GetChildItem("Hair_Up_Button")
        CXWnd*        HairColorUpButton;     // +0x168  GetChildItem("Hair_Color_Up_Button")
        CXWnd*        EyesUpButton;          // +0x16C  GetChildItem("Eyes_Up_Button")
        CXWnd*        BeardUpButton;         // +0x170  GetChildItem("Beard_Up_Button")
        CXWnd*        BeardColorUpButton;    // +0x174  GetChildItem("Beard_Color_Up_Button")
        CXWnd*        WodeUpButton;          // +0x178  GetChildItem("Wode_Up_Button")
        };
    };
    union {   // +0x17C the seven rows' text pieces (GetSidlPiece 0x0056efb0 results): ShowButtonGroup 0x0041a2c6 indexes them, the ctor 0x00419e8d names them
        CStaticScreenPieceTemplate* FeatureText[7];
        struct {
        CStaticScreenPieceTemplate* FaceText;              // +0x17C  our local name m_faceText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* HairText;              // +0x180  our local name m_hairText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* HairColorText;         // +0x184  our local name m_hairColorText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* EyesText;              // +0x188  our local name m_eyesText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* BeardText;             // +0x18C  our local name m_beardText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* BeardColorText;        // +0x190  our local name m_beardColorText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        CStaticScreenPieceTemplate* WodeText;              // +0x194  our local name m_wodeText; the ctor 0x00419e8d stores it; ShowButtonGroup 0x0041a2c6 sets the piece's shown byte (+0x60) through FeatureText
        };
    };
    short         Race;                  // +0x198  our local name m_race; 1 reads, 2 writes: Init 0x0041a1bf, OnProcessFrame 0x0041a484
    char          Unknown19A[0x2];       // +0x19A  no access found
    int           Mode;                  // +0x19C  our local name m_mode; 3 reads, 10 writes: WndNotification, CFacePick
    unsigned char FaceSel;               // +0x1A0  our local name m_faceSel; 5 reads, 9 writes: CycleThroughFHEB, SetFaceSelectionsFromPlayer
    unsigned char EyeColor1Sel;          // +0x1A1  our local name m_eyeColor1Sel; 1 reads, 2 writes: WndNotification, SetFaceSelectionsFromPlayer
    unsigned char EyeColor2Sel;          // +0x1A2  our local name m_eyeColor2Sel; 2 reads, 1 writes: CycleThroughFHEB, WndNotification
    unsigned char HairStyleSel;          // +0x1A3  our local name m_hairStyleSel; 1 reads, 1 writes: WndNotification, SetFaceSelectionsFromPlayer
    unsigned char BeardStyleSel;         // +0x1A4  our local name m_beardStyleSel; 1 reads, 1 writes: WndNotification, SetFaceSelectionsFromPlayer
    unsigned char HairColorSel;          // +0x1A5  our local name m_hairColorSel; 2 reads, 1 writes: CycleThroughFHEB, WndNotification
    unsigned char BeardColorSel;         // +0x1A6  our local name m_beardColorSel; 2 reads, 1 writes: CycleThroughFHEB, WndNotification
    unsigned char BaseFace;              // +0x1A7  our local name m_baseFace; 2 reads, 0 writes: CycleThroughFHEB

};                                                                // 0x1A8 bytes

#define g_pFacePick            g_0x0063d5dc   // 0x0063d5dc  new CFacePick

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CFacePick* g_0x0063d5dc;   // g_pFacePick

#endif // CFACEPICK_H
