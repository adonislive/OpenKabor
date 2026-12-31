// CParamFrameTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b5bd0 calls the CParamClass ctor); `new 0x64`; vtable 0x005eb10c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMFRAMETEMPLATE_H
#define CPARAMFRAMETEMPLATE_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamFrameTemplate : public CParamClass {   // vtable 0x005eb10c
public:
    CParamFrameTemplate& operator=(const CParamFrameTemplate& src);           // 0x00598380 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005b5c60 (override of CParamClass::GetStreamSize; vtable slot 1)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b5c70 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b5d80 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b5e90 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b6230 (override of CParamClass::WriteToXMLSOM)

    CParamFrameTemplate();                                                    // 0x005b5bd0
    virtual ~CParamFrameTemplate() {}                                         // dtor 0x00597d00, deleting 0x00597d70 (compiler-generated from the ctor file)

    int   TopLeft;                                                              // +0x20 XML key "TopLeft" (an object id: class << 16 | item)
    int   Top;                                                                   // +0x24 XML key "Top" (an object id: class << 16 | item)
    int   TopRight;                                                              // +0x28 XML key "TopRight" (an object id: class << 16 | item)
    int   RightTop;                                                              // +0x2C XML key "RightTop" (an object id: class << 16 | item)
    int   Right;                                                                 // +0x30 XML key "Right" (an object id: class << 16 | item)
    int   RightBottom;                                                           // +0x34 XML key "RightBottom" (an object id: class << 16 | item)
    int   BottomRight;                                                           // +0x38 XML key "BottomRight" (an object id: class << 16 | item)
    int   Bottom;                                                                // +0x3C XML key "Bottom" (an object id: class << 16 | item)
    int   BottomLeft;                                                            // +0x40 XML key "BottomLeft" (an object id: class << 16 | item)
    int   LeftTop;                                                               // +0x44 XML key "LeftTop" (an object id: class << 16 | item)
    int   Left;                                                                  // +0x48 XML key "Left" (an object id: class << 16 | item)
    int   LeftBottom;                                                            // +0x4C XML key "LeftBottom" (an object id: class << 16 | item)
    int   Middle;                                                                // +0x50 XML key "Middle" (an object id: class << 16 | item)
    int   OverlapLeft;                                                           // +0x54 XML key "OverlapLeft"
    int   OverlapTop;                                                            // +0x58 XML key "OverlapTop"
    int   OverlapRight;                                                          // +0x5C XML key "OverlapRight"
    int   OverlapBottom;                                                         // +0x60 XML key "OverlapBottom"
};                                                                // 0x64 bytes

#endif // CPARAMFRAMETEMPLATE_H
