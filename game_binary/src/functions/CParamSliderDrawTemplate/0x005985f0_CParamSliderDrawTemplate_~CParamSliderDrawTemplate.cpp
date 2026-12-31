// 0x005985f0 CParamSliderDrawTemplate::~CParamSliderDrawTemplate (Mac, MMOBUGS EQClasses.h:3424 ~CParamSliderDrawTemplate()): an
// empty body; the compiler destroys SavedCursors and the thumb (+0x20, a CParamButtonDrawTemplate), then the CParamClass base

#pragma optimize("t", on)

#include "CXStr.h"

// CXMLData: base-most, 2 CXStr, OUT-OF-LINE dtor = 0x005c19d0
#include "CXMLData.h"

// CParam (vtbl 0x5eb0c4) and CParamClass (vtbl 0x5eb0ac, CXStr at 0x1c):
// both INLINE dtors, from their headers
#include "CParamClass.h"

// the cursor array's element: the real CXMLSOMCursor (dtor 0x0040218e; was the stand-in struct Elem8, whose ??1Elem8 has no definer)
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"   // the cursor array

// CParamSliderDrawTemplate: vtable 0x5eb184 (CParamSliderDrawTemplate.h's); the thumb at +0x20, SavedCursors at +0x74
// (the exception handlers): eqgame's unwind of the +0x20 member jumps to ~CParamButtonDrawTemplate 0x00597c70
// (the same code as ~CParamClass 0x00597850, another copy), so the member is a CParamButtonDrawTemplate (0x48 bytes).
#include "CParamSliderDrawTemplate.h"   // the real class

CParamSliderDrawTemplate::~CParamSliderDrawTemplate() {}   // 0x005985f0

#pragma optimize("", on)
