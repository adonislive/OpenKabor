// CParamPoint.h -- shared class header.
// Base CParam (was CXMLData; CParam sits between them, see CParam.h) (the ctor 0x005b28d0 calls the CXMLData ctor first); `new 0x24`; vtable 0x005eb094, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy). Slots 0..3 point at CParamSize's code (0x005978f0, 0x005b2940, 0x005b2950, 0x005b2aa0): identical functions folded by the linker: CParamPoint's GetStreamSize / ReadFromStream / WriteToStream are written beside CParamSize's in those files (compiler_generated.txt fold lines), its dtor inline here.
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMPOINT_H
#define CPARAMPOINT_H

#include "CParam.h"

class CParamPoint : public CParam {   // vtable 0x005eb094
public:
    CParamPoint& operator=(const CParamPoint& src);   // 0x005afce0 (CParamSize's code, folded)
    CParamPoint();                              // 0x005b28d0
    virtual ~CParamPoint() {}                    // slot 0: deleting (folded, see above) (inline: the derived dtors inline it)
    virtual int  GetStreamSize();                // slot 1: folded into CParamSize's (see above)
    virtual void ReadFromStream(CMemoryStream& ds);       // slot 2: folded into CParamSize's (see above)
    virtual void WriteToStream(CMemoryStream& ds);        // slot 3: folded into CParamSize's (see above)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b2990 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b29e0 slot 5

    int   X;                                // +0x1C XML key "X"
    int   Y;                                // +0x20 XML key "Y"
};                                               // 0x24 bytes

#endif // CPARAMPOINT_H
