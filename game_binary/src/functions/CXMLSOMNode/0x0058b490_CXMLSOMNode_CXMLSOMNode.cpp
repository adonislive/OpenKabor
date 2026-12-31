// 0x0058b490 CXMLSOMNode::CXMLSOMNode (MMOBUGS CXMLSOMNode(), private): its members (the three strings, the attribute and child
// arrays, empty), then NodeType 0, SourceLine -1, RefCount 1
#include "CXMLSOMNode.h"
#pragma optimize("t", on)

CXMLSOMNode::CXMLSOMNode()   // 0x0058b490
{
    RefCount = 1;
    NodeType = 0;
    SourceLine = -1;
}
#pragma optimize("", on)
