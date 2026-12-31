// CParamUi2DAnimation.h -- shared class header.
// Base CParamClass (the ctor 0x005b42c0 calls the CParamClass ctor); `new 0x64`; vtable 0x005eb0dc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMUI2DANIMATION_H
#define CPARAMUI2DANIMATION_H

#include "CParamClass.h"
#include "CParamFrame.h"
class CXMLSOMCursor;   // the saved cursors' element (forward: the array's pages are pointers)
#include "ArrayClass2.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamUi2DAnimation : public CParamClass {   // vtable 0x005eb0dc
public:
    CParamUi2DAnimation();                                                    // 0x005b42c0
    virtual ~CParamUi2DAnimation();                                           // 0x00597ad0
    virtual int GetStreamSize();                                              // 0x005b4390 (override of CParamClass::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b43f0 (override of CParamClass::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b44e0 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b45b0 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b4940 (override of CParamClass::WriteToXMLSOM; vtable slot 5)

    bool Cycle;                        // +0x20 XML key "Cycle"
    bool Grid;                         // +0x21 XML key "Grid"
    bool Vertical;                     // +0x22 XML key "Vertical"
    int CellWidth;                     // +0x24 XML key "CellWidth"
    int CellHeight;                    // +0x28 XML key "CellHeight"
    ArrayClass2<CParamFrame> Frames;   // +0x2C XML key "Frames" (each read by its own ReadFromXMLSOM)
    ArrayClass2<CXMLSOMCursor> SavedCursors; // +0x48 the saved cursor stack (scratch: ReadFromXMLSOM keeps the document's cursors here while it searches the children)
};                                                                // 0x64 bytes

#endif // CPARAMUI2DANIMATION_H
