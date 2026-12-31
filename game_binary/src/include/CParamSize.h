// CParamSize.h -- shared class header.
// Base CParam (was CXMLData; CParam sits between them, see CParam.h) (the ctor 0x005b2a30 calls the CXMLData ctor first); `new 0x24`; vtable 0x005eb07c, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMSIZE_H
#define CPARAMSIZE_H

#include "CParam.h"

class CParamSize : public CParam {   // vtable 0x005eb07c
public:
    CParamSize();                               // 0x005b2a30
    virtual ~CParamSize() {}                     // slot 0: deleting 0x005978f0 (inline: the derived dtors inline it)
    CParamSize& operator=(const CParamSize& src);// 0x005afce0 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // slot 1: 0x005b2940
    virtual void ReadFromStream(CMemoryStream& ds);       // 0x005b2950 slot 2
    virtual void WriteToStream(CMemoryStream& ds);        // 0x005b2aa0 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b2ae0 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b2b30 slot 5

    int   CX;                               // +0x1C XML key "CX"
    int   CY;                               // +0x20 XML key "CY"
};                                               // 0x24 bytes

#endif // CPARAMSIZE_H
