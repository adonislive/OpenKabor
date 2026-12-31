#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0058bbc0 CXMLSOMNodePtr::operator-> (MMOBUGS CXMLSOMNode* operator->() const): Assure 0x0058b250, then the node
#include "CXMLSOMNodePtr.h"

CXMLSOMNode* CXMLSOMNodePtr::operator->() const   // 0x0058bbc0
{
    Assure(); // 0x0058b250
    return Node;
}
