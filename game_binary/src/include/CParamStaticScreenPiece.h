// CParamStaticScreenPiece.h -- shared class header.
// Base CParamScreenPiece (the ctor 0x005b9870 calls the CParamScreenPiece ctor first); `new 0xe0`; vtable 0x005eb214, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: operator= (the copy-assignment decision), non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMSTATICSCREENPIECE_H
#define CPARAMSTATICSCREENPIECE_H

#include "CParamScreenPiece.h"

class CParamStaticScreenPiece : public CParamScreenPiece {   // vtable 0x005eb214
public:
    CParamStaticScreenPiece();                  // 0x005b9870
    virtual ~CParamStaticScreenPiece() {}        // slot 0: deleting 0x00599140; dtor 0x00599160 (both compiler-generated from the ctor file)
    virtual int  GetStreamSize();                // slot 1: 0x005b98d0
    virtual void ReadFromStream(CMemoryStream& ds);       // slot 2: 0x005b98e0
    virtual void WriteToStream(CMemoryStream& ds);        // slot 3: 0x005b9930
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b9970 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b99b0 slot 5

    bool  AutoDraw;                              // +0xDC XML key "AutoDraw" (the ctor 0x005b9870 sets 1)
};                                               // 0xE0 bytes

#endif // CPARAMSTATICSCREENPIECE_H
