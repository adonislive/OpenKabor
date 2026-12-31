// CParamFrame.h -- shared class header.
// Base CParamClass (the ctor 0x005b31e0 calls the CParamClass ctor); `new 0xe8`; vtable 0x005eb064.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMFRAME_H
#define CPARAMFRAME_H

#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "CParamRGB.h"
class CXMLSOMCursor;   // the saved cursors' element (forward: the array's pages are pointers)
#include "ArrayClass2.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamFrame : public CParamClass {   // vtable 0x005eb064
public:
    CParamFrame();                                                            // 0x005b31e0
    virtual ~CParamFrame();                                                   // 0x00597910 (vector deleting dtor 0x0059d8f0)
    virtual int  GetStreamSize();                                             // 0x005b3350 (override of CParamClass::GetStreamSize; vtable slot 1)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b3420 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b3530 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b3640 (override of CParamClass::ReadFromXMLSOM; vtable slot 4)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b3d10 (override of CParamClass::WriteToXMLSOM; vtable slot 5)

    CXStr Texture;                     // +0x20 XML key "Texture"
    CParamPoint Location;              // +0x24 XML key "Location" (read by its own ReadFromXMLSOM)
    CParamSize Size;                   // +0x48 XML key "Size" (read by its own ReadFromXMLSOM)
    CParamPoint Hotspot;               // +0x6C XML key "Hotspot" (read by its own ReadFromXMLSOM)
    int Duration;                      // +0x90 XML key "Duration" (the ctor 1000)
    ArrayClass2<CParamRGB> Shading;    // +0x94 XML key "Shading"
    ArrayClass2<CParamRGB> Specular;   // +0xB0 XML key "Specular"
    ArrayClass2<CXMLSOMCursor> SavedCursors; // +0xCC the saved cursor stack (scratch: ReadFromXMLSOM keeps the document's cursors here while it searches the children)
};                                                                // 0xE8 bytes

#endif // CPARAMFRAME_H
