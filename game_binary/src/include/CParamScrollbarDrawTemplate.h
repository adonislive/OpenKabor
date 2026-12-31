// CParamScrollbarDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b65d0 calls the CParamClass ctor); `new 0x164`; vtable 0x005eb124.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSCROLLBARDRAWTEMPLATE_H
#define CPARAMSCROLLBARDRAWTEMPLATE_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CParamButtonDrawTemplate.h"
#include "CParamFrameTemplate.h"
#include "CParamRGB.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

class CParamScrollbarDrawTemplate : public CParamClass {   // vtable 0x005eb124
public:
    CParamScrollbarDrawTemplate& operator=(const CParamScrollbarDrawTemplate& src); // 0x005981d0 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005b66c0 (override of CParamClass::GetStreamSize; vtable slot 1)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b6720 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b6780 (override of CParamClass::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b67e0 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b6c50 (override of CParamClass::WriteToXMLSOM; vtable slot 5)

    CParamScrollbarDrawTemplate();                                            // 0x005b65d0
    virtual ~CParamScrollbarDrawTemplate() {}                                 // dtor 0x00597d90, deleting 0x00597f50 (compiler-generated from the ctor file)

    CParamButtonDrawTemplate UpButton;                                        // +0x20 XML key "UpButton"
    CParamButtonDrawTemplate DownButton;                                      // +0x68 XML key "DownButton"
    CParamFrameTemplate      Thumb;                                           // +0xB0 XML key "Thumb"
    CXStr                    MiddleTextureInfo;                               // +0x114 XML key "MiddleTextureInfo"
    CParamRGB                MiddleTint;                                      // +0x118 XML key "MiddleTint"
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x148 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here) (its Reset 0x005922d0)
};                                                                // 0x164 bytes

#endif // CPARAMSCROLLBARDRAWTEMPLATE_H
