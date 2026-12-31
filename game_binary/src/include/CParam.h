// CParam.h -- shared class header.
// Base CXMLData. Sits between CXMLData and CParamClass / CParamSize / CParamPoint (read from the binary: CParamClass's
// dtor 0x00597850 stores CParamClass's vtable, then CParam's 0x005eb0c4, then calls ~CXMLData; CParamSize's deleting dtor
// 0x005978f0 calls ~CParam 0x005978e0). Vtable 0x005eb0c4, 6 slots: 0 = deleting dtor 0x005978f0 (the same folded code
// as CParamSize's), 1..5 = CXMLData's (no other overrides). No fields: sizes and offsets of the derived classes unchanged.
// Name: the Mac binary's CParam::CParam(), CParam::~CParam(), "vtable for CParam".
#ifndef CPARAM_H
#define CPARAM_H

#include "CXMLData.h"

class CParam : public CXMLData {   // vtable 0x005eb0c4 (6 slots)
public:
    CParam() {}                                  // inline: eqgame inlines it into the derived ctors (they call CXMLData's ctor 0x005c19b0 directly; no definer)
    virtual ~CParam() {}                         // slot 0: deleting 0x005978f0; dtor 0x005978e0 (inline here, as the derived dtors inline it; its out-of-line copy 0x005978e0 is compiler-made)
};                                               // 0x1C bytes (no fields)

#endif // CPARAM_H
