// CScreenPieceTemplate.h -- shared class header.
// No base found (the ctor 0x0057dbe0 calls no known class ctor); vtable 0x005eacb0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSCREENPIECETEMPLATE_H
#define CSCREENPIECETEMPLATE_H

#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass2.h"

class CParamScreenPiece;   // the ctor's parameter
class CScreenPieceTemplate {   // vtable 0x005eacb0; 0x60 bytes. Every field is copied from CParamScreenPiece by the ctor 0x0057dbe0
public:
    CScreenPieceTemplate(CParamScreenPiece* params);   // 0x0057dbe0 (Mac: CScreenPieceTemplate(CParamScreenPiece*))
    virtual ~CScreenPieceTemplate();                  // slot 0 (dtor)
    CXStr GetName() const;                            // 0x00598770 (the name at +0x20; MMOBUGS)
    bool IsType(unsigned int type) const;             // 0x0057ded0 (Mac IsType(unsigned int), MMOBUGS IsType(unsigned int) const; was ours, isTypeInCollection): whether RuntimeTypes holds type

    ArrayClass2<int>  RuntimeTypes;       // +0x04  the ctor adds 0xE and each class on top adds its own id; CSidlManager::GetScreenPieceEnum 0x0059b220 reads the last; IsType 0x0057ded0 searches them
    CXStr             Item;               // +0x20  the XML item attribute (CXMLData::Name); GetName returns it (Zeal ControlTemplate Item)
    unsigned int      XMLIndex;           // +0x24  XML class index (high half) and item index (low half); CreateXWndFromTemplate passes it as the window id
    CXStr             ScreenID;           // +0x28  XML ScreenID (CParamScreenPiece +0x20)
    int               Font;               // +0x2C  XML Font (+0x24): DrawSidlPiece and CreateXWndFromTemplate index the font list with it
    unsigned char     RelativePosition;   // +0x30  XML RelativePosition (+0x28)
    unsigned char     AutoStretch;        // +0x31  XML AutoStretch (+0x74): the ctor copies the four offsets only while set
    unsigned char     TopAnchorToTop;     // +0x32  XML (+0x75); CreateXWndFromTemplate copies it to CXWnd +0x98
    unsigned char     BottomAnchorToTop;  // +0x33  XML (+0x77); to CXWnd +0x99
    unsigned char     LeftAnchorToLeft;   // +0x34  XML (+0x76); to CXWnd +0x9A
    unsigned char     RightAnchorToLeft;  // +0x35  XML (+0x78); to CXWnd +0x9B (+0x36..+0x37: alignment)
    int               TopAnchorOffset;    // +0x38  XML (+0x7C); to CXWnd +0x88
    int               BottomAnchorOffset; // +0x3C  XML (+0x80); to CXWnd +0x8C
    int               LeftAnchorOffset;   // +0x40  XML (+0x84); to CXWnd +0x90
    int               RightAnchorOffset;  // +0x44  XML (+0x88); to CXWnd +0x94
    CXRect            Rect;               // +0x48  GetRectFromParamPointSize of the XML Location and Size
    CXStr             Text;               // +0x58  TranslateString of the XML Text (+0x8C)
    unsigned long     TextColor;          // +0x5C  GetD3DCOLOR of the XML TextColor (+0x90); DrawSidlPiece; CreateXWndFromTemplate copies it to CXWnd +0x68
};                                                    // 0x60 bytes

#endif // CSCREENPIECETEMPLATE_H
