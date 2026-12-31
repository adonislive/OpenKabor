// CParamButton.h -- shared class header.
// Base CParamControl (the ctor 0x005bbd50 calls the CParamControl ctor); `new 0x1ac`; vtable 0x005eb1cc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMBUTTON_H
#define CPARAMBUTTON_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CParamButtonDrawTemplate.h"

class CParamButton : public CParamControl {   // vtable 0x005eb1cc
public:
    CParamButton& operator=(const CParamButton& src);                         // 0x005b1080 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bbe50 (override of CParamControl::GetStreamSize)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bc040 (override of CParamControl::ReadFromXMLSOM)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bbee0 (override of CParamControl::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bbf90 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bc550 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamButton();                                                           // 0x005bbd50
    virtual ~CParamButton();                                                  // 0x00598c50 (deleting 0x00598e70, compiler-generated from the ctor file)

    bool  Style_Checkbox;                                                     // +0xE8 XML key "Style_Checkbox" (the ctor sets 0)
    CXStr RadioGroup;                                                         // +0xEC XML key "RadioGroup"
    CXStr Text;                                                               // +0xF0 XML key "Text" (hides CParamScreenPiece::Text)
    CParamButtonDrawTemplate ButtonDrawTemplate;                              // +0xF4 XML key "ButtonDrawTemplate"
    CXStr SoundPressed;                                                       // +0x13C XML key "SoundPressed"
    CXStr SoundUp;                                                            // +0x140 XML key "SoundUp"
    CXStr SoundFlyby;                                                         // +0x144 XML key "SoundFlyby"
    CParamPoint DecalOffset;                                                  // +0x148 XML key "DecalOffset"
    CParamSize  DecalSize;                                                    // +0x16C XML key "DecalSize"
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x190 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here)
};                                                                // 0x1AC bytes

#endif // CPARAMBUTTON_H
