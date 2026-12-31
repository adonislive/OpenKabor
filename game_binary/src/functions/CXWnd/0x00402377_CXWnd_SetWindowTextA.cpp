
// 0x00402377 CXWnd_SetWindowTextA
// SEH from the CXStr argument's destructor; stores the text in Text
#include "CXStr.h"
#include "CXWnd.h"
// 0x00402377
void CXWnd::SetWindowTextA(CXStr text) {   // CXWnd vtable 0x005eaa94 slot 59 (0x00402377)
    Text = text;
}
// Link-steering item, NOT recovered source: eqgame's run after SetWindowTextA holds the
// pick-any ~CXMLSOMNode 0x004023da and ~CXMLSOMAttribute 0x00402574. /ORDER places their code from any object, but their EH
// funclets / FuncInfo land with the producing object; this object loads ahead of today's producers (0x0058b070 / 0x005926a0),
// so making it emit them puts their EH data at eqgame's place. The helper is never called (/OPT:REF drops it).
#include "CXMLSOMNode.h"
inline CXMLSOMNode::~CXMLSOMNode() {}             // 0x004023da (as 0x0058b070 defines it)
inline CXMLSOMAttribute::~CXMLSOMAttribute() {}   // 0x00402574
#pragma inline_depth(0)
void tu_context_00402377_1(CXMLSOMNode* n, CXMLSOMAttribute* a)   // Link-steering item, NOT recovered source
{
    n->CXMLSOMNode::~CXMLSOMNode();
    a->CXMLSOMAttribute::~CXMLSOMAttribute();
}
#pragma inline_depth()
