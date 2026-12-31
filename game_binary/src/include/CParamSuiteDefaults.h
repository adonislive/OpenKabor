// CParamSuiteDefaults.h -- shared class header.
// Base CParamClass (the ctor 0x005c0e10 calls the CParamClass ctor); `new 0x3c`; vtable 0x005ebb04.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSUITEDEFAULTS_H
#define CPARAMSUITEDEFAULTS_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSuiteDefaults : public CParamClass {   // vtable 0x005ebb04
public:
    CParamSuiteDefaults& operator=(const CParamSuiteDefaults& src);           // 0x005b24c0 (written out: the fields one by one)
    CParamSuiteDefaults();                                                     // 0x005c0e10
    virtual ~CParamSuiteDefaults();                                               // 0x005c0ea0
    virtual int  GetStreamSize();                                             // 0x005c0f10 (override of CParamClass::GetStreamSize; vtable 0x005ebb04 slot 1, eqgame.exe)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005c0f20 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005c0fb0 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005c1040 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005c1210 (override of CParamClass::WriteToXMLSOM)

    int   DefaultWindowDrawTemplate;  // +0x20 XML key "DefaultWindowDrawTemplate" (an object id: class << 16 | item)
    int   CursorDefault;              // +0x24 XML key "CursorDefault" (an object id: class << 16 | item)
    int   CursorResizeNS;             // +0x28 XML key "CursorResizeNS" (an object id: class << 16 | item)
    int   CursorResizeEW;             // +0x2C XML key "CursorResizeEW" (an object id: class << 16 | item)
    int   CursorResizeNESW;           // +0x30 XML key "CursorResizeNESW" (an object id: class << 16 | item)
    int   CursorResizeNWSE;           // +0x34 XML key "CursorResizeNWSE" (an object id: class << 16 | item)
    int   CursorDrag;                 // +0x38 XML key "CursorDrag" (an object id: class << 16 | item)
};                                                                // 0x3C bytes

#endif // CPARAMSUITEDEFAULTS_H
