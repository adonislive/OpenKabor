// CParamStaticHeader.h -- shared class header.
// Base CParamStaticScreenPiece (the ctor 0x005ba280 calls the CParamStaticScreenPiece ctor); `new 0x134`; vtable 0x005eb9cc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSTATICHEADER_H
#define CPARAMSTATICHEADER_H

#include "CParamStaticScreenPiece.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticHeader : public CParamStaticScreenPiece {   // vtable 0x005eb9cc
public:
    CParamStaticHeader& operator=(const CParamStaticHeader& src);             // 0x005b0b80 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005ba530 (override of CParamStaticScreenPiece::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005ba570 (override of CParamStaticScreenPiece::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005ba5c0 (override of CParamStaticScreenPiece::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005ba610 (override of CParamStaticScreenPiece::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005ba8a0 (override of CParamStaticScreenPiece::WriteToXMLSOM; vtable slot 5)

    CParamStaticHeader();                                                     // 0x005ba280
    virtual ~CParamStaticHeader();                                            // 0x005ba370 (written: its own vtable stored first; deleting 0x005ba350)
    int   FrameTemplate;                                                      // +0xE0 XML key "FrameTemplate" (an object id: class << 16 | item) (the ctor sets 0)
    CXStr TextReference;                                                      // +0xE4 XML key "TextReference"
    CParamRGB TextColor;                                                      // +0xE8 XML key "TextColor" (hides CParamScreenPiece::TextColor)
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x118 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here)
};                                                                // 0x134 bytes

#endif // CPARAMSTATICHEADER_H
