// CXMLSOMParser::ParseNode (0x005acd40) -- a start tag (ParseStartTag 0x005ac860), then unless it is empty the text or the child nodes
// (ParseNodeList 0x005acb30), then the end tag (ParseEndTag 0x005aca40)
// (Mac, MMOBUGS EQClasses.h:4998 bool ParseNode())
#include "Interlocked.h"
#pragma optimize("a", on)
#include "CXStr.h"   // under "a" only: CXStr's out-of-line ~CXStr takes the binary's /Os form; "t" follows (CXStr checklist item 15)
#pragma optimize("t", on)
#include "CXMLSOMNode.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMParser.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }   // placement (as the original file's explicit ctor call)
bool CXMLSOMParser::ParseNode()   // 0x005acd40
{
    bool isEmpty;
    if (ParseStartTag(isEmpty) && !isEmpty) {                         // 0x005ac860
        CParseTokXML* d = Tokenizer;
        if (d->TokenText.rep != 0 && ((int*)d->TokenText.rep)[2] > 0) {
            CXMLSOMCursor* slot = &Document->Cursor();               // 0x0058b510
            if (slot->Node.Node == 0) {
                CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                o = o ? ::new (o) CXMLSOMNode : 0;                    // 0x0058b490
                slot->Node.Node = o;
                o->RefCount = 1;
            }
            CXMLSOMNode* obj = slot->Node.Node;
            obj->Value = Tokenizer->TokenText;                    // 0x00576140
            CXStr startTagName = StartTagName;
            ParseEndTag(startTagName);                      // 0x005aca40
        } else {
            CXStr startTagName = StartTagName;
            if (ParseNodeList()) {                                    // 0x005acb30
                ParseEndTag(startTagName);                  // 0x005aca40
            }
        }
    }
    return HasError == 0;
}
