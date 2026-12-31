// CParamControl.h -- shared class header.
// Base CParamScreenPiece (the ctor 0x005bab20 calls the CParamScreenPiece ctor first); `new 0xe8`; vtable 0x005eb1e4, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMCONTROL_H
#define CPARAMCONTROL_H

#include "CParamScreenPiece.h"

class CParamControl : public CParamScreenPiece {   // vtable 0x005eb1e4
public:
    CParamControl();                            // 0x005bab20
    virtual ~CParamControl() {}                  // slot 0: deleting 0x00598c30; dtor 0x00598ab0 (inline: the derived dtors inline it)
    CParamControl& operator=(const CParamControl& src);// 0x005affd0 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // 0x005baba0 slot 1
    virtual void ReadFromStream(CMemoryStream& ds);       // slot 2: 0x005babd0
    virtual void WriteToStream(CMemoryStream& ds);        // slot 3: 0x005bac70
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005bad10 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005bae30 slot 5

    bool  Style_VScroll;                         // +0xDC XML key "Style_VScroll": style bit 0x1 (the ctor 0x005bab20 stores each byte)
    bool  Style_HScroll;                         // +0xDD XML key "Style_HScroll": style bit 0x2
    bool  Style_Transparent;                     // +0xDE XML key "Style_Transparent": style bit 0x400
    bool  Style_Border;                          // +0xDF XML key "Style_Border": style bit 0x40
    CXStr TooltipReference;                      // +0xE0 XML key "TooltipReference" (the dtors free it)
    int   DrawTemplate;                          // +0xE4 XML key "DrawTemplate" (an object id: class << 16 | item)
};                                               // 0xE8 bytes

#endif // CPARAMCONTROL_H
