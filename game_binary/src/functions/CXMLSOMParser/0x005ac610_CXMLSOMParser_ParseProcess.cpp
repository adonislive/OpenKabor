#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CXMLSOMParser::ParseProcess (0x005ac610) -- "<?name attr="value" ...?>": the cursor's node (made if missing) takes the name, then
// each attribute (its name from ParseNameSpaceToken 0x005ac7f0, then its value) is appended to its attributes; false on an error
// (Mac, MMOBUGS EQClasses.h:5000 bool ParseProcess())
// Source shape: the attribute's two members are assigned one by one (the original inlines CXMLSOMAttribute's assignment)
#pragma optimize("t", on)
#include "CXMLSOMNode.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMParser.h"
#pragma optimize("", on)   // (placement): CXMLSOMAttribute in the default state, so its dtor's copy is the binary's /Os form (0x00402574)
inline CXMLSOMAttribute::~CXMLSOMAttribute() {}   // the real class (CXStr value; ~AttrPair_ve() {} }): its dtor inline here, in the default state, so this object's out-of-line copy is the binary's /Os form at 0x00402574 under its real name (one copy with 0x005926a0's)
#pragma optimize("t", on)   // back on after it

bool CXMLSOMParser::ParseProcess()   // 0x005ac610
{
    Accept((ETokTypeXML)6);                           // 0x005ac590
    Accept((ETokTypeXML)9);                           // 0x005ac590
    CParseTokXML* pd = Tokenizer;
    CXMLSOMCursor* slot = &Document->Cursor();           // 0x0058b510 (the cursor's node)
    int zero = 0;
    if ((int)slot->Node.Node == zero) {
        CXMLSOMNode* p = new CXMLSOMNode;             // 0x00591b00; 0x0058b490
        slot->Node.Node = p;
        p->RefCount = 1;
    }
    CXMLSOMNode* node = slot->Node.Node;
    node->Name = pd->TokenText;                  // 0x00576140

    while (1) {
        if (HasError != 0) {
done:
            return HasError == 0;
        }
        Tokenizer->NextToken();                       // 0x005abe50
        switch (Tokenizer->TokenType) {
        case 7:
            goto done;
        case 9:
          {
            CXMLSOMAttribute attr;
            ParseNameSpaceToken(attr.Name); // 0x005ac7f0
            Accept((ETokTypeXML)0xa);                 // 0x005ac590
            Accept((ETokTypeXML)0xb);                 // 0x005ac590
            CParseTokXML* md = Tokenizer;
            attr.Value = md->TokenText; // 0x00576140
            slot = &Document->Cursor();        // 0x0058b510
            if ((int)slot->Node.Node == zero) {
                CXMLSOMNode* p2 = new CXMLSOMNode;    // 0x00591b00; 0x0058b490
                slot->Node.Node = p2;
                p2->RefCount = 1;
            }
            ArrayClass2<CXMLSOMAttribute>* h = &(slot->Node.Node)->Attributes;
            int cnt = h->Count;
            if (cnt >= zero) {
                int n = cnt + 1;
                h->Assure(n); // 0x005926a0
                if (h->Valid)
                    h->Count = n;
                if (h->Valid) {
                    CXMLSOMAttribute* entry = &h->Pages[cnt >> h->PageShift][h->PageMask & cnt];
                    entry->Name = attr.Name; // 0x00576140
                    entry->Value = attr.Value; // 0x00576140
                }
            }
          }
            break;
        default:
            SetError("Expected processing attributes or ?>");     // 0x005ac450; 0x0062b7fc
            if (HasError != 0)   // Source shape: this test after SetError 0x005ac450, though the loop tests HasError again
                break;
        }
    }
}
#pragma optimize("", on)
