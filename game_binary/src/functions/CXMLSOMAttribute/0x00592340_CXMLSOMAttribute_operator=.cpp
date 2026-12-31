// 0x00592340 CXMLSOMAttribute::operator= -- copies the two CXStrs
#include "CXMLSOMAttribute.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

CXMLSOMAttribute& CXMLSOMAttribute::operator=(const CXMLSOMAttribute& other)   // 0x00592340
{
    Name = other.Name; // 0x00576140
    Value = other.Value; // 0x00576140
    return *this;
}
// Link-steering item, NOT recovered source:
// eqgame's run after operator= holds the vector deleting dtors of CXMLSOMSimpleType and CXMLSOMElementType. The helpers are
// never called (/OPT:REF drops them); at inline_depth(0) under "t" each delete[] calls the ??_E instead of expanding it, so VC6
// makes the ??_E here in eqgame's /Ot form and order. The element dtors are declared only (0x0058ff40 / 0x0058f9d0).
#include "CXMLSOMSimpleType.h"
#include "CXMLSOMElementType.h"
#pragma inline_depth(0)
void tu_context_00592340_1(CXMLSOMSimpleType* p) { delete[] p; }    // Link-steering item, NOT recovered source
void tu_context_00592340_2(CXMLSOMElementType* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
