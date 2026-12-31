// 0x00590ce0 CXMLSOMDocumentBase::ValidateData -- each data element must name a known element type and item
// member function
#include "Interlocked.h"


class CXStr;


#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)

// Left on purpose: HashTable_0x00580b70 is ValidateData's local table (ArrayClass2.h's fields) with its page cleanup, whose
// out-of-line copy keeps this name (compiler_generated.txt's stand-in references row for 0x00580b70, ~ArrayClass2<int>).
struct HashTable_0x00580b70 {   // 0x00580b70's class name; HashTable's layout below (ArrayClass2.h's fields to +0x18)
    int PageSize;           // 0x00
    int PageMask;           // 0x04
    int PageShift;          // 0x08
    int** Pages;            // 0x0c
    int Count;              // 0x10
    int PageCount;          // 0x14
    void Destroy() {                       // 0x00580b70; named helper WITH inline body -> per-site split
        int i = 0;
        if (i < PageCount) {
            do {
                int* e = Pages[i];
                ::operator delete(e);  // 0x005c63b3
                i++;
            } while (i < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0; PageCount = 0; Count = 0;
        Pages = 0; PageCount = 0; Count = 0;
    }
};

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable {
    int PageSize;                // 0x00
    int PageMask;               // 0x04
    int PageShift;              // 0x08
    int** Pages;             // 0x0c
    int Count;           // 0x10
    int PageCount;               // 0x14
    char Valid;                // 0x18
    HashTable(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; ArrayClass2.h's init, declined into its out-of-line copy here as in the original (N=0; sweep 0 identical, 4 identical, 8 identical, 12 identical, 16 identical, 24 929 B)
    // above, the class name 0x00580b70's other callers use; its out-of-line copy from this file is the binary's 0x00580b70
    // (compiler_generated.txt; 0x00580b70's own file retired, stand-in references row)
    ~HashTable() { ((HashTable_0x00580b70*)this)->Destroy(); }   // 0x00580b70
};



bool CXMLSOMDocumentBase::ValidateData()   // 0x00590ce0
{
    CXMLSOMDocumentBase* const self_ = this;
    if (!CursorFind(CXStr("Schema"))) {    // 0x0058bed0; 0x0062ace0
        ErrorMsg = "Expected a Schema section";               // 0x00576190; 0x0062acc4
        return 0;
    }
    while (CursorNextSibling()) {                    // 0x0058bdd0
        CXMLSOMCursor* item = &Cursor();             // 0x0058b510
        item->Node.Assure();                         // 0x0058b250
        CXMLSOMNode* ip = item->Node.Node;
        if (ip->NodeType != 0)
            continue;
        {
            CXMLSOMCursor* cp = &Cursor();           // 0x0058b510
            cp->Node.Assure();                       // 0x0058b250
            CXMLSOMNode* sh = cp->Node.Node;
            CXStr elementName = sh->Name;
            HashTable schemaItemsTable(0x20);
            if (!Schema.GetElementTypeList(elementName, *(ArrayClass2<int>*)&schemaItemsTable)) {   // 0x00591270
                CXStr errorMsg;
                ((CXStr*)(&errorMsg))->PrintString("Data error - Expecting an element type %s", elementName.operator char*());   // 0x0062b428
                SetErrorMsgAtCursor(errorMsg);           // 0x0058e810
                return 0;
            }
            {
                int v = schemaItemsTable.Pages[0 >> schemaItemsTable.PageShift][0 & schemaItemsTable.PageMask];
                CXMLSOMElementType* bucket = &self_->Schema.ElementTypes.Pages[v >> self_->Schema.ElementTypes.PageShift][self_->Schema.ElementTypes.PageMask & v];
                CXStr itemName;
                if (!GetAttrValueStr(CXStr("item"), itemName)) {   // 0x0058c1b0; 0x0062acbc
                    CXStr errorMsg;
                    ((CXStr*)(&errorMsg))->PrintString("Data error - Expecting a item %s", itemName.operator char*());   // 0x0062b404
                    SetErrorMsgAtCursor(errorMsg);           // 0x0058e810
                    return 0;
                }
                if (bucket->GetItemIdx(itemName) < 0) {   // 0x005910e0
                    CXStr errorMsg;
                    ((CXStr*)(&errorMsg))->PrintString("Data error - Expecting a item %s", itemName.operator char*());   // 0x0062b404
                    SetErrorMsgAtCursor(errorMsg);           // 0x0058e810
                    return 0;
                }
                if (!ValidateDataElements(*bucket)) {   // 0x00590b60
                    return 0;
                }
            }
        }
    }
    return 1;
}
#pragma optimize("", on)
