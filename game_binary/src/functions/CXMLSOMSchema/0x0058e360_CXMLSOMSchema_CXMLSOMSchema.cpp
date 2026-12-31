// CXMLSOMSchema::CXMLSOMSchema (0x0058e360) -- the two arrays' inline ctors
#pragma optimize("t", on)
#include "CXMLSOMSchema.h"

CXMLSOMSchema::CXMLSOMSchema()   // 0x0058e360
{
}
// Link-steering item, NOT recovered source: eqgame's run after
// the ctor holds ~CXMLSOMSchema (its members' teardown, as 0x0058dc90 writes it). The helper is never called (/OPT:REF drops it);
// at inline_depth(0) the explicit dtor stays a call, so VC6 makes ~CXMLSOMSchema out of line here under "t".
// (eqgame's ~CXMLSOMSchema has a 13-state FuncInfo, this file's had 1): the element
// classes' dtors visible inline, as 0x0058dc90's TU has them, so the schema teardown tracks their members' states.
inline CXMLSOMSimpleType::~CXMLSOMSimpleType() {}     // 0x0058ff40
inline CXMLSOMElementType::~CXMLSOMElementType() {}   // 0x0058f9d0
inline CXMLSOMSchema::~CXMLSOMSchema() {}   // 0x0058e3d0
#pragma inline_depth(0)
void tu_context_0058e360_1(CXMLSOMSchema* p) { p->CXMLSOMSchema::~CXMLSOMSchema(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// (the file now ends in "t": the unwind's ~ArrayClass2<CXMLSOMSimpleType> is a template member, instantiated at the end of the
// file under the state there -- in the default state it came out /Os, a jmp to Reset, not eqgame's /Ot 0x00591f60)
