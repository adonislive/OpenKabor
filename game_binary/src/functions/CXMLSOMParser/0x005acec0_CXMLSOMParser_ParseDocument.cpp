// CXMLSOMParser::ParseDocument (0x005acec0) -- the document's top-level nodes (after Init 0x0058b070, CursorInit 0x0058b2f0): each a
// new child (the first) or sibling with its line and file; a comment keeps its text, "<?...?>" goes to ParseProcess 0x005ac610, an
// element to ParseNode 0x005acd40
// (Mac, MMOBUGS EQClasses.h:4995 bool ParseDocument())
#include "CXStr.h"
#include "CXMLSOMNode.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMParser.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }   // placement (as the original file's explicit ctor call)
// Left on purpose (measured): CXStr_t_5acec0 is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) the file does not compile (C2664: '__thiscall CXStr::CXStr(const char *,int)' : cannot convert parameter 1 from 'class CXMLSOMP).
// It also carries inline member bodies that this function's code expands.
struct CXStr_t_5acec0 {   // the temporaries: built in place by GetCurFile
    int rep;
    ~CXStr_t_5acec0() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; } // 0x00575dc0
    CXStr_t_5acec0(CXMLSOMParser* self, CXStr** outPtr) { *outPtr = (((CParseTokensXML*)self)->*(CXStr* (CParseTokensXML::*)(CXStr*))&CParseTokensXML::GetCurFile)((CXStr*)this); }   // 0x005ac550 (definer returns CXStr by value; re-typed to this file's explicit result pointer)
};
#pragma optimize("t", on)
bool CXMLSOMParser::ParseDocument()   // 0x005acec0
{
    Document->Init();                                // 0x0058b070
    Document->CursorInit();                          // 0x0058b2f0
    char isFirstNode = 1;

    while (1) {
        // Left on purpose (measured): HasError read plainly, the function compiles to other code of the same size
        if (*(volatile char*)&HasError != 0) goto done;
        Tokenizer->NextToken();                           // 0x005abe50
        switch (Tokenizer->TokenType) {
        case 5:
            if (isFirstNode) {
                isFirstNode = 0;
                Document->CursorNewChild();                  // 0x0058b550
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();     // 0x0058b510
                p->Node.Assure();     // 0x0058b250
                CXMLSOMNode* pNode = p->Node.Node;
                {
                    pNode->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();     // 0x0058b510
                    q->Node.Assure();     // 0x0058b250
                    CXMLSOMNode* qNode = q->Node.Node;
                    qNode->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            } else {
                Document->CursorNewSibling();                // 0x0058b780
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();     // 0x0058b510
                p->Node.Assure();     // 0x0058b250
                CXMLSOMNode* pNode = p->Node.Node;
                {
                    pNode->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();     // 0x0058b510
                    q->Node.Assure();     // 0x0058b250
                    CXMLSOMNode* qNode = q->Node.Node;
                    qNode->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            }
            {
                CXMLSOMCursor* r = &Document->Cursor();     // 0x0058b510
                r->Node.Assure();     // 0x0058b250
                CXMLSOMNode* rNode = r->Node.Node;
                rNode->NodeType = 1;   // a comment
                CParseTokXML* rd = Tokenizer;
                CXMLSOMCursor* s = &Document->Cursor();     // 0x0058b510
                s->Node.Assure();     // 0x0058b250
                CXMLSOMNode* sNode = s->Node.Node;
                sNode->Name = rd->TokenText;   // CXStr::operator=(const CXStr&) 0x00576140
            }
            break;
        case 6:
            if (isFirstNode) {
                isFirstNode = 0;
                Document->CursorNewChild();                  // 0x0058b550
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();     // 0x0058b510
                p->Node.Assure();     // 0x0058b250
                CXMLSOMNode* pNode = p->Node.Node;
                {
                    pNode->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();     // 0x0058b510
                    q->Node.Assure();     // 0x0058b250
                    CXMLSOMNode* qNode = q->Node.Node;
                    qNode->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            } else {
                Document->CursorNewSibling();                // 0x0058b780
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();     // 0x0058b510
                p->Node.Assure();     // 0x0058b250
                CXMLSOMNode* pNode = p->Node.Node;
                {
                    pNode->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();     // 0x0058b510
                    q->Node.Assure();     // 0x0058b250
                    CXMLSOMNode* qNode = q->Node.Node;
                    qNode->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            }
            {
                CXMLSOMCursor* r = &Document->Cursor();     // 0x0058b510
                r->Node.Assure();     // 0x0058b250
                CXMLSOMNode* rNode = r->Node.Node;
                rNode->NodeType = 2;   // a processing instruction
                Tokenizer->HasPushback = 1;
                ParseProcess();                       // 0x005ac610
            }
            break;
        case 1:
            if (isFirstNode) {
                isFirstNode = 0;
                Document->CursorNewChild();                  // 0x0058b550
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();   // 0x0058b510
                if (p->Node.Node == 0) {
                    CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                    p->Node.Node = o ? ::new (o) CXMLSOMNode : 0;   // 0x0058b490
                    p->Node.Node->RefCount = 1;
                }
                {
                    CXMLSOMNode* pn = p->Node.Node;
                    pn->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();   // 0x0058b510
                    if (q->Node.Node == 0) {
                        CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                        q->Node.Node = o ? ::new (o) CXMLSOMNode : 0;   // 0x0058b490
                        q->Node.Node->RefCount = 1;
                    }
                    CXMLSOMNode* qn = q->Node.Node;
                    qn->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            } else {
                Document->CursorNewSibling();                // 0x0058b780
                int idx = (Tokenizer != 0) ? Tokenizer->Line + 1 : 0;
                CXMLSOMCursor* p = &Document->Cursor();   // 0x0058b510
                if (p->Node.Node == 0) {
                    CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                    p->Node.Node = o ? ::new (o) CXMLSOMNode : 0;   // 0x0058b490
                    p->Node.Node->RefCount = 1;
                }
                {
                    CXMLSOMNode* pn = p->Node.Node;
                    pn->SourceLine = idx;
                    CXStr* tp;
                    CXStr_t_5acec0 temp(this, &tp);          // GetCurFile 0x005ac550, its result address explicit
                    CXMLSOMCursor* q = &Document->Cursor();   // 0x0058b510
                    if (q->Node.Node == 0) {
                        CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                        q->Node.Node = o ? ::new (o) CXMLSOMNode : 0;   // 0x0058b490
                        q->Node.Node->RefCount = 1;
                    }
                    CXMLSOMNode* qn = q->Node.Node;
                    qn->SourceFile = *tp;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            }
            {
                CXMLSOMCursor* r = &Document->Cursor();   // 0x0058b510
                if (r->Node.Node == 0) {
                    CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                    r->Node.Node = o ? ::new (o) CXMLSOMNode : 0;   // 0x0058b490
                    r->Node.Node->RefCount = 1;
                }
                r->Node.Node->NodeType = 0;
                Tokenizer->HasPushback = 1;
                ParseNode();                          // 0x005acd40
            }
            break;
        default:
            SetError("ParseDocument() Syntax Error");                     // 0x005ac450; 0x0062b884
            break;
        case 0x11:
            goto done;
        }
    }
done:
    return HasError == 0;
}
#pragma optimize("", on)
