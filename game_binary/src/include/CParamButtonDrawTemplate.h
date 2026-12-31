// CParamButtonDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b4c10 calls the CParamClass ctor first); `new 0x48`; vtable 0x005eb0f4, 6 slots read from the binary:
// 0 = scalar deleting dtor, 1 = GetStreamSize, 2 = ReadFromStream, 3 = WriteToStream, 4 = ReadFromXMLSOM,
// 5 = WriteToXMLSOM (the CXMLData.h signatures, shared by the CParam* hierarchy).
// Not declared yet: non-virtual helpers. Fields: named after the XML keys they hold (see each member).
#ifndef CPARAMBUTTONDRAWTEMPLATE_H
#define CPARAMBUTTONDRAWTEMPLATE_H

#include "CParamClass.h"

class CParamButtonDrawTemplate : public CParamClass {   // vtable 0x005eb0f4
public:
    CParamButtonDrawTemplate();                 // 0x005b4c10
    virtual ~CParamButtonDrawTemplate() {}       // slot 0: deleting 0x00597ce0; dtor 0x00597c70 (both compiler-generated from the ctor file)
    CParamButtonDrawTemplate& operator=(const CParamButtonDrawTemplate& src);// 0x00598440 (written out: a compiler-generated copy does not give these bytes)
    virtual int  GetStreamSize();                // 0x005b4c90 slot 1
    virtual void ReadFromStream(CMemoryStream& ds);       // 0x005b4ca0 slot 2
    virtual void WriteToStream(CMemoryStream& ds);        // 0x005b4d50 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // 0x005b4e00 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // 0x005b5080 slot 5

    int   Normal;                                                               // +0x20 XML key "Normal" (an object id: class << 16 | item)
    int   Pressed;                                                               // +0x24 XML key "Pressed" (an object id: class << 16 | item)
    int   Flyby;                                                                 // +0x28 XML key "Flyby" (an object id: class << 16 | item)
    int   Disabled;                                                              // +0x2C XML key "Disabled" (an object id: class << 16 | item)
    int   PressedFlyby;                                                          // +0x30 XML key "PressedFlyby" (an object id: class << 16 | item)
    int   NormalDecal;                                                           // +0x34 XML key "NormalDecal" (an object id: class << 16 | item)
    int   PressedDecal;                                                          // +0x38 XML key "PressedDecal" (an object id: class << 16 | item)
    int   FlybyDecal;                                                            // +0x3C XML key "FlybyDecal" (an object id: class << 16 | item)
    int   DisabledDecal;                                                         // +0x40 XML key "DisabledDecal" (an object id: class << 16 | item)
    int   PressedFlybyDecal;                                                     // +0x44 XML key "PressedFlybyDecal" (an object id: class << 16 | item)
};                                               // 0x48 bytes

#endif // CPARAMBUTTONDRAWTEMPLATE_H
