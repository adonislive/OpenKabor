class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005bd9a0 CParamSpellGem::~CParamSpellGem (Mac, MMOBUGS EQClasses.h:3440): destroys SavedCursors
// (ArrayClass2<CXMLSOMCursor>::Reset 0x005922d0's body, below) and SpellGemDrawTemplate, then the CParamControl base. The base chain
// is the real CParamControl.h, so the EH unwind calls the real dtors, whose copies here are the binary's; the draw-template member is
// the file's own CParamSpellGemDrawTemplate (see its note). The main's inlining is the inline budget:
// ~CParamSpellGemDrawTemplate's (0x005b58d0) dead-read knob, 10 reads (8-12 give the binary's bytes; 4 and 16 do not, measured).

#include "CXStr.h"
#include "CXMLData.h"
#include "CXMLSOMCursor.h"   // the 8-byte page element, dtor 0x0040218e
// CXStr_mem in the default state, so its dtor's copy is the binary's ~CXStr 0x00402247
// Left on purpose (measured): CXStr_mem is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CXStr_mem {
    int* rep; void FreeRep(int* oldRep);   // 0x00575dc0
    ~CXStr_mem() {
        if (rep) ((CXStr*)this)->FreeRep((int)(rep)); rep = 0; // 0x00575dc0
        (void)sizeof((delete[] (CXMLSOMCursor*)0, 0));   // no code (unevaluated): the file's first delete[] of CXMLSOMCursor, so the compiler-generated ??_ECXMLSOMCursor is made here in the default state -- the binary's 75 B 0x00402143 (made under "t" it is 84 B)
    }
};

#pragma optimize("t", on)   // the real headers' inline dtors are made here, in the binary's /Ot form (as their ctor files)
#include "ArrayClass2.h"
// ArrayClass2<CXMLSOMCursor>::Reset 0x005922d0: the header's generic body as an explicit specialization (an ordinary inline
// function is made where it is written: here, under "t", the binary's 98 B; the generic template member is made at the end of
// the file instead)
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];   // 0x00402143 ??_ECXMLSOMCursor
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
#include "CParamControl.h"

// The draw-template member: CParamSpellGemDrawTemplate.h's class as written there (same virtuals in the same order, so a vtable copy
// made here equals the header's), with the dtor inline here and its knob kept; the ordinary definer 0x005b58d0 wins by name.
// Left on purpose (measured): this file's own CParamSpellGemDrawTemplate, with the members it uses named as CParamSpellGemDrawTemplate.h; with CParamSpellGemDrawTemplate.h in its place the object's first code section is 448 bytes, not 432.
class CParamSpellGemDrawTemplate : public CParamClass {   // vtable 0x005eb984
public:
    virtual int  GetStreamSize();                      // 0x005b5940
    virtual void ReadFromStream(CMemoryStream&);                // 0x005b5950
    virtual void WriteToStream(CMemoryStream&);                 // 0x005b59a0
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                // 0x005b59f0
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                 // 0x005b5ae0
    CParamSpellGemDrawTemplate();                      // 0x005b5850
    int   Holder;                                      // +0x20 (CParamSpellGemDrawTemplate.h's fields)
    int   Background;                                  // +0x24
    int   Highlight;                                   // +0x28
    virtual ~CParamSpellGemDrawTemplate() { int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9]; }   // inline-cost knob (dead reads, DCE'd): the main's inline budget, see the head comment
};
// Left on purpose: this file keeps its own declaration of CParamSpellGem for its draw-template member above (its dtor
// inline here with the knob). Member names as CParamSpellGem.h.
struct CParamSpellGem : CParamControl {
    CParamSpellGemDrawTemplate SpellGemDrawTemplate;   // +0xE8
    int SpellIconOffsetX;                              // +0x114
    int SpellIconOffsetY;                              // +0x118
    ArrayClass2<CXMLSOMCursor> SavedCursors;           // +0x11C
    virtual ~CParamSpellGem();
};

// 0x005bd9a0
CParamSpellGem::~CParamSpellGem()
{
}   // SavedCursors' dtor (ArrayClass2<CXMLSOMCursor>::Reset, above) and the bases' run here
#pragma optimize("", on)
