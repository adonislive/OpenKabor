class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x00599040 CParamTextureInfo::~CParamTextureInfo (Mac, MMOBUGS EQClasses.h:3597 ~CParamTextureInfo()): an empty body; the compiler
// destroys SavedCursors and Size (its CParam part, see the note on the class), then the CParamClass base

#pragma optimize("t", on)

#include "CXStr.h"

// CXMLData: base-most, vtbl 0x5eb16c, 2 CXStr, OUT-OF-LINE dtor = 0x005c19d0
#include "CXMLData.h"

// CParam (vtbl 0x5eb0c4) and CParamClass (vtbl 0x5eb0ac, CXStr at 0x1c):
// both INLINE dtors, from their headers
#include "CParamClass.h"

// the cursor array's element: the real CXMLSOMCursor (dtor 0x0040218e; was the stand-in struct Elem8, whose ??1Elem8 has no definer)
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"   // the cursor array

// CParamTextureInfo: vtable 0x5eb22c (CParamTextureInfo.h's); Size at +0x20, SavedCursors at +0x44
// Left on purpose (measured): this file keeps its own declaration of CParamTextureInfo. Its +0x20 Size is
// written as CParamSize's CParam part and its CX / CY: as CParamSize the unwind calls ~CParamSize and this object makes a copy of it
// (eqgame's unwind calls ~CParam 0x005978e0). Member names as CParamTextureInfo.h / CParamSize.h.
struct CParamTextureInfo : public CParamClass {   // base was L2_F
    CParam Size;                            // 0x20-0x3c
    int SizeCX, SizeCY;                     // 0x3c-0x44 (CParamSize's CX / CY)
    ArrayClass2<CXMLSOMCursor> SavedCursors;   // 0x44-0x60
    virtual ~CParamTextureInfo();
    virtual int  GetStreamSize();             // 0x005b2c20 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005b2c40 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005b2c70 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005b2ca0 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005b2fe0 slot 5
};

CParamTextureInfo::~CParamTextureInfo() {}   // 0x00599040

//: eqgame's run after ??_GCParamTextureInfo holds the pick-any copies
// ??_GCParamStaticScreenPiece 0x00599140 and ??1CParamStaticScreenPiece 0x00599160. The helper below is never called
// (/OPT:REF drops it); VC6 compiles the copies it references right after it. ~CParamStaticScreenPiece never stores its
// own vptr, so only the inlined copy ctor's vptr store makes VC6 emit the vtable, its ??_G and then the ??_G's ??1.
#include "CParamStaticScreenPiece.h"
CParamStaticScreenPiece* tu_context_00599040(const CParamStaticScreenPiece* p) { return new CParamStaticScreenPiece(*p); }   // Link-steering item, NOT recovered source

#pragma optimize("", on)
