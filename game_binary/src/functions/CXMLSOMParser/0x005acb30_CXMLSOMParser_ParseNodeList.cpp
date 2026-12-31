// CXMLSOMParser::ParseNodeList (0x005acb30) -- the child nodes: at each start tag a new child (CursorNewChild 0x0058b550, the first)
// or sibling (CursorNewSibling 0x0058b780) with its line and file, parsed by ParseNode 0x005acd40; up to the end tag
// (CursorPop 0x0058bda0 after children)
// (Mac, MMOBUGS EQClasses.h:4999 bool ParseNodeList())
#include "CXStr.h"
#include "CXMLSOMNode.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMParser.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }   // placement (as the original file's explicit ctor call)
static inline CXMLSOMNode* getOrCreate(CXMLSOMDocumentBase* c)
{
    CXMLSOMCursor* slot = &c->Cursor();               // 0x0058b510
    if (slot->Node.Node == 0) {
        CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
        o = o ? ::new (o) CXMLSOMNode : 0;            // 0x0058b490
        slot->Node.Node = o;
        o->RefCount = 1;
    }
    return slot->Node.Node;
}
bool CXMLSOMParser::ParseNodeList()   // 0x005acb30
{
    char isFirstNode = 1;
    while (1) {
        // Left on purpose (measured): HasError read plainly, the function compiles to other code of the same size
        if (*(volatile char*)&HasError != 0) goto done;
        Tokenizer->NextToken();                       // 0x005abe50
        switch (Tokenizer->TokenType) {
        case 1:
            if (isFirstNode) {
                isFirstNode = 0;
                Document->CursorNewChild();                  // 0x0058b550
                int lineNumber = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();            // 0x0058b510
                p->Node.Assure();     // 0x0058b250
                CXMLSOMNode* pNode = p->Node.Node;
                {
                    pNode->SourceLine = lineNumber;
                    getOrCreate(Document)->SourceFile = GetCurFile(); // 0x005ac550; 0x00576140
                }
            } else {
                Document->CursorNewSibling();                // 0x0058b780
                int lineNumber = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMNode* p = getOrCreate(Document);
                {
                    p->SourceLine = lineNumber;
                    getOrCreate(Document)->SourceFile = GetCurFile(); // 0x005ac550; 0x00576140
                }
            }
            Tokenizer->HasPushback = 1;
            ParseNode();                                 // 0x005acd40
            break;
        case 5:
            break;
        default:
            SetError("ParseNodeList() SyntaxError");        // 0x005ac450; 0x0062b868
            break;
        case 2:
            if (!isFirstNode) Document->CursorPop();     // 0x0058bda0
            Tokenizer->HasPushback = 1;
            goto done;
        }
    }
done:
    return HasError == 0;
}
#pragma optimize("", on)
