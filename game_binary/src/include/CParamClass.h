// CParamClass.h -- shared class header.
// Base CParam (was CXMLData; CParam sits between them, see CParam.h) (the ctor 0x005b2540 calls the CXMLData ctor first); `new 0x20`; vtable 0x005eb0ac, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMCLASS_H
#define CPARAMCLASS_H

#include "CParam.h"

class CParamClass : public CParam {   // vtable 0x005eb0ac
public:
    CParamClass();                              // 0x005b2540
    virtual ~CParamClass() {}                    // slot 0: deleting 0x005978c0; dtor 0x00597850 (inline here, as the derived dtors inline it)
    CParamClass& operator=(const CParamClass& src);// 0x005984f0 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // 0x005b25a0 slot 1
    virtual void ReadFromStream(CMemoryStream& ds);       // slot 2: 0x005b25c0
    virtual void WriteToStream(CMemoryStream& ds);        // slot 3: 0x005b25f0
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b2620 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b2660 slot 5

    CXStr Item;                                  // +0x1C XML key "item"; the ctor 0x005b2540 calls the CXStr ctor, the dtors free it
};                                               // 0x20 bytes

#endif // CPARAMCLASS_H
