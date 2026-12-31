// CParamScreenPiece.h -- shared class header.
// Base CParamClass (the ctor 0x005b8710 calls the CParamClass ctor first); `new 0xdc`; vtable 0x005eb19c, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMSCREENPIECE_H
#define CPARAMSCREENPIECE_H

#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "CParamRGB.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

class CParamScreenPiece : public CParamClass {   // vtable 0x005eb19c
public:
    CParamScreenPiece();                        // 0x005b8710
#ifdef LINK_STEERING_CParamScreenPiece   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CParamScreenPiece(int);
#endif
    virtual ~CParamScreenPiece() {}              // slot 0: deleting 0x005987b0; dtor 0x005987d0 (inline: the derived dtors inline it)
    CParamScreenPiece& operator=(const CParamScreenPiece& src);// 0x005afe00 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // 0x005b8820 slot 1
    virtual void ReadFromStream(CMemoryStream& ds);       // 0x005b8880 slot 2
    virtual void WriteToStream(CMemoryStream& ds);        // 0x005b89c0 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // slot 4: 0x005b8ae0
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // slot 5: 0x005b91e0

    CXStr ScreenID;                              // +0x20 XML key "ScreenID"; CXWnd::GetChildItem(name) compares it
    int   Font;                                  // +0x24 XML key "Font": an index into the font list (the ctor 0x005b8710 sets 3)
    bool  RelativePosition;                      // +0x28 XML key "RelativePosition": style bit 0x80 (the ctor sets 1)
    CParamPoint Location;                        // +0x2C XML key "Location" (the ctor 0x005b8710 calls the CParamPoint ctor 0x005b28d0)
    CParamSize  Size;                            // +0x50 XML key "Size" (the ctor calls the CParamSize ctor 0x005b2a30)
    bool  AutoStretch;                           // +0x74 XML key "AutoStretch": style bit 0x100 (the ctor sets 0)
    bool  TopAnchorToTop;                        // +0x75 XML key "TopAnchorToTop" (the ctor sets 1)
    bool  LeftAnchorToLeft;                      // +0x76 XML key "LeftAnchorToLeft" (1)
    bool  BottomAnchorToTop;                     // +0x77 XML key "BottomAnchorToTop" (1)
    bool  RightAnchorToLeft;                     // +0x78 XML key "RightAnchorToLeft" (1)
    int   TopAnchorOffset;                       // +0x7C XML key "TopAnchorOffset" (the ctor sets 0)
    int   BottomAnchorOffset;                    // +0x80 XML key "BottomAnchorOffset" (0)
    int   LeftAnchorOffset;                      // +0x84 XML key "LeftAnchorOffset" (0)
    int   RightAnchorOffset;                     // +0x88 XML key "RightAnchorOffset" (0)
    CXStr Text;                                  // +0x8C XML key "Text"
    CParamRGB   TextColor;                       // +0x90 XML key "TextColor" (the ctor calls the CParamRGB ctor 0x005b2670)
    ArrayClass2<CXMLSOMCursor> SavedCursors;     // +0xC0 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here) (its Reset 0x005922d0)
};                                               // 0xDC bytes

#endif // CPARAMSCREENPIECE_H
