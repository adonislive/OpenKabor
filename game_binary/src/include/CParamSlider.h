// CParamSlider.h -- shared class header.
// Base CParamControl (the ctor 0x005be8a0 calls the CParamControl ctor); `new 0xec`; vtable 0x005eba74.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSLIDER_H
#define CPARAMSLIDER_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSlider : public CParamControl {   // vtable 0x005eba74
public:
    CParamSlider& operator=(const CParamSlider& src);                         // 0x005b1a00 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bea80 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bea90 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005beac0 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005beaf0 (override of CParamControl::ReadFromXMLSOM; vtable slot 4)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005beb70 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamSlider();                                                       // 0x005be8a0
    int   SliderArt;                                                          // +0xE8 XML key "SliderArt" (an object id: class << 16 | item) (the ctor sets 0)
};                                                                // 0xEC bytes

#endif // CPARAMSLIDER_H
