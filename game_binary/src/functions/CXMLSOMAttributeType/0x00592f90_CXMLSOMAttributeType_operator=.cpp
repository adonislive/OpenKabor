// 0x00592f90 CXMLSOMAttributeType::operator= (MMOBUGS operator=(const CXMLSOMAttributeType&)): copies its five strings (Name, Type,
// Unknown08, Unknown0C, Unknown10) and returns itself; SetElementIdx 0x00592d40 copies an element type's attributes with it
#include "CXMLSOMAttributeType.h"
#pragma optimize("t", on)

CXMLSOMAttributeType& CXMLSOMAttributeType::operator=(const CXMLSOMAttributeType& src)   // 0x00592f90
{
    Name = src.Name;   // CXStr::operator=(const CXStr&) 0x00576140
    Type = src.Type;
    Unknown08 = src.Unknown08;
    Unknown0C = src.Unknown0C;
    Unknown10 = src.Unknown10;
    return *this;
}
// Link-steering item, NOT recovered source: eqgame's run after
// operator= holds ??_ECXMLSOMAttributeType. The helper is never called (/OPT:REF drops it); at inline_depth(0) under "t" its
// delete[] calls the ??_E instead of expanding it, so VC6 makes the ??_E here in eqgame's /Ot form. Element dtor declared only (0x0058fc70).
#pragma inline_depth(0)
void tu_context_00592f90_1(CXMLSOMAttributeType* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
