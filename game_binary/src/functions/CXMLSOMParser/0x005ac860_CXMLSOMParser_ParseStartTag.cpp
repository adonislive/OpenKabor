// CXMLSOMParser::ParseStartTag (0x005ac860) -- "<name attr="value" ...>" or "/>": the cursor's node takes the name and the
// attributes (each appended, CXMLSOMAttribute::operator= 0x00592340); isEmptyTag says which
// (Mac, MMOBUGS EQClasses.h:5001 bool ParseStartTag(bool&))
// Source shape: the page index (hi) in a statement of its own before the element's address
#include "CXStr.h"
#include "CXMLSOMNode.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMParser.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }   // placement (as the original file's explicit ctor call)
#pragma optimize("", on)   // (placement): CXMLSOMAttribute in the default state, so its dtor's copy is the binary's /Os form (0x00402574)
inline CXMLSOMAttribute::~CXMLSOMAttribute() {}   // the real class (CXStr value; ~AttributePair() {} }): its dtor inline here, in the default state, so this object's out-of-line copy is the binary's /Os form at 0x00402574 under its real name (one copy with 0x005926a0's)
#pragma optimize("t", on)   // back on after it

bool CXMLSOMParser::ParseStartTag(bool& isEmptyTag)   // 0x005ac860
{
    Accept((ETokTypeXML)1);                           // 0x005ac590
    Accept((ETokTypeXML)9);                           // 0x005ac590
    CXStr tagName;
    ParseNameSpaceToken(tagName);                     // 0x005ac7f0
    CXMLSOMCursor* item = &Document->Cursor();       // 0x0058b510
    item->Node.Assure();                         // 0x0058b250
    CXMLSOMNode* obj = item->Node.Node;
    obj->Name = tagName;   // CXStr::operator=(const CXStr&) 0x00576140
    StartTagName = tagName;        // CXStr::operator=(const CXStr&) 0x00576140

    while (1) {
        if (HasError != 0) {
cleanup:
            return HasError == 0;
        }
        Tokenizer->NextToken();                       // 0x005abe50
        switch (Tokenizer->TokenType) {
        case 3:
            isEmptyTag = 0;
            goto cleanup;
        case 4:
            isEmptyTag = 1;
            goto cleanup;
        case 9:
        {
            CXMLSOMAttribute pair;
            ParseNameSpaceToken(pair.Name);           // 0x005ac7f0
            Accept((ETokTypeXML)0xa);                 // 0x005ac590
            Accept((ETokTypeXML)0xb);                 // 0x005ac590
            CParseTokXML* md = Tokenizer;
            pair.Value = md->TokenText;   // CXStr::operator=(const CXStr&) 0x00576140

            item = &Document->Cursor();              // 0x0058b510
            if (item->Node.Node == 0) {
                obj = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
                if (obj != 0)
                    obj = ::new (obj) CXMLSOMNode;    // 0x0058b490
                else
                    obj = 0;
                item->Node.Node = obj;
                obj->RefCount = 1;
            }
            ArrayClass2<CXMLSOMAttribute>* ha = &item->Node.Node->Attributes;
            int idx = ha->Count;
            if (idx >= 0) {
                int newCount = idx + 1;
                ha->Assure(newCount);   // 0x005926a0
                if (ha->Valid)
                    ha->Count = newCount;
                if (ha->Valid) {
                    int hi = idx >> ha->PageShift;
                    (ha->Pages[hi] + (ha->PageMask & idx))->operator=(*(CXMLSOMAttribute*)&pair);   // 0x00592340
                }
            }
        }
            break;
        default:
            SetError("ParseTag() Syntax Error");                  // 0x005ac450; 0x0062b824
            break;
        }
    }
}
#pragma optimize("", on)
