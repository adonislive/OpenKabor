// CParamRGB.h -- shared class header.
// Base CParamClass (the ctor 0x005b2670 calls the CParamClass ctor first); `new 0x30`; vtable 0x005eb13c, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMRGB_H
#define CPARAMRGB_H

#include "CParamClass.h"

class CParamRGB : public CParamClass {   // vtable 0x005eb13c
public:
    CParamRGB();                                // 0x005b2670
    virtual ~CParamRGB() {}                      // slot 0: deleting 0x0059d890 (inline: the derived dtors inline it)
    CParamRGB& operator=(const CParamRGB& src);  // 0x00598540 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // slot 1: 0x005b26e0
    virtual void ReadFromStream(CMemoryStream& ds);       // 0x005b26f0 slot 2
    virtual void WriteToStream(CMemoryStream& ds);        // 0x005b2750 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b27b0 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b2840 slot 5

    int   Alpha;                                                                // +0x20 XML key "Alpha"
    int   R;                                                                     // +0x24 XML key "R"
    int   G;                                                                     // +0x28 XML key "G"
    int   B;                                                                     // +0x2C XML key "B"
};                                               // 0x30 bytes

#endif // CPARAMRGB_H
