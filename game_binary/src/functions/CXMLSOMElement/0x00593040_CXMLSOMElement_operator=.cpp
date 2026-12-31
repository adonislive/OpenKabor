// 0x00593040 CXMLSOMElement::operator= (Mac, MMOBUGS operator=(const CXMLSOMElement&)): copies the members (the name, the type and its
// class / item, min / max occurs, the default value, the flags) and returns itself; SetElementIdx 0x00592d40 copies elements with it
#include "CXMLSOMElement.h"
#pragma optimize("t", on)

CXMLSOMElement& CXMLSOMElement::operator=(const CXMLSOMElement& src)   // 0x00593040
{
    Name = src.Name;   // CXStr::operator=(const CXStr&) 0x00576140
    Type = src.Type;
    TypeClass = src.TypeClass;
    TypeItem = src.TypeItem;
    MinOccurs = src.MinOccurs;
    MaxOccurs = src.MaxOccurs;
    DefaultValue = src.DefaultValue;
    IsInternal = src.IsInternal;
    Unknown1D = src.Unknown1D;
    Unknown1E = src.Unknown1E;
    Unknown20 = src.Unknown20;
    Unknown24 = src.Unknown24;
    Unknown28 = src.Unknown28;
    return *this;
}
// Link-steering item, NOT recovered source (row 0x005930d0, the owner helper of the
// de-define route): eqgame's run after operator= holds ??_ECXMLSOMElement 0x005930d0. The helper below is never called
// (/OPT:REF drops it); at inline_depth(0) under "t" its delete[] calls the vector deleting dtor instead of expanding it, so
// VC6 makes ??_ECXMLSOMElement here in eqgame's /Ot form. The element dtor inline as 0x005932e0 has it (0x0058fb50).
inline CXMLSOMElement::~CXMLSOMElement() {}   // 0x0058fb50
#pragma inline_depth(0)
void tu_context_00593040_1(CXMLSOMElement* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
