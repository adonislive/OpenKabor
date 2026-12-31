// CParamGauge.h -- shared class header.
// Base CParamControl (the ctor 0x005bca90 calls the CParamControl ctor); `new 0x1b4`; vtable 0x005eba14.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMGAUGE_H
#define CPARAMGAUGE_H

#include "CParamControl.h"
#include "CParamGaugeDrawTemplate.h"
#include "CParamRGB.h"
class CXMLSOMCursor;   // the saved cursors' element (forward: the array's pages are pointers)
#include "ArrayClass2.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamGauge : public CParamControl {   // vtable 0x005eba14
public:
    CParamGauge& operator=(const CParamGauge& src);                           // 0x005b12e0 (written out: the fields one by one)
    CParamGauge();                                                            // 0x005bca90
    virtual ~CParamGauge();                                                   // 0x005bcbb0
    virtual int GetStreamSize();                                              // 0x005bcd90 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bcdd0 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bce90 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bcf50 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bd470 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamGaugeDrawTemplate GaugeDrawTemplate; // +0xE8 XML key "GaugeDrawTemplate" (read by its own ReadFromXMLSOM)
    int EQType;                        // +0x120 XML key "EQType"
    CParamRGB FillTint;                // +0x124 XML key "FillTint"
    bool DrawLinesFill;                // +0x154 XML key "DrawLinesFill"
    CParamRGB LinesFillTint;           // +0x158 XML key "LinesFillTint"
    int TextOffsetX;                   // +0x188 XML key "TextOffsetX"
    int TextOffsetY;                   // +0x18C XML key "TextOffsetY"
    int GaugeOffsetX;                  // +0x190 XML key "GaugeOffsetX"
    int GaugeOffsetY;                  // +0x194 XML key "GaugeOffsetY" (the ctor 0x10)
    ArrayClass2<CXMLSOMCursor> SavedCursors; // +0x198 the saved cursor stack (scratch: ReadFromXMLSOM keeps the document's cursors here while it searches the children)
};                                                                // 0x1B4 bytes

#endif // CPARAMGAUGE_H
