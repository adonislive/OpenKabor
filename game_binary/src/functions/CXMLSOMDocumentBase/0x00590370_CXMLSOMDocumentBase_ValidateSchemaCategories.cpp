#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
#pragma inline_depth(0)
void tu_context_00590370(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: CXStr's copy ctor compiled out of line first (as 0x0058d2b0)
#pragma inline_depth()
// 0x00590370 CXMLSOMDocumentBase::ValidateSchemaCategories -- the Schema section's categories: each item into the schema
#include "Interlocked.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"







#pragma optimize("ty", on)
bool CXMLSOMDocumentBase::ValidateSchemaCategories()   // 0x00590370
{
    if (!CursorFind(CXStr("Schema"))) {     // 0x0058bed0; 0x0062ace0
        ErrorMsg = "Expected a Schema section";                // 0x00576190; 0x0062acc4
        return 0;
    }
    while (CursorNextSibling()) {                    // 0x0058bdd0
        CXMLSOMCursor* item = &Cursor();             // 0x0058b510
        item->Node.Assure();                         // 0x0058b250
        CXMLSOMNode* ip = item->Node.Node;
        if (ip->NodeType != 0)
            continue;
        CXMLSOMCursor* cp = &Cursor();               // 0x0058b510
        cp->Node.Assure();                           // 0x0058b250
        CXMLSOMNode* sh = cp->Node.Node;
        CXStr elementName = sh->Name;
        if (!Schema.FindElementType(elementName)) {      // 0x005915a0
            CXStr tmp;
            tmp.PrintString("Schema error - Expecting valid ElementType %s", (char*)elementName);   // 0x00578110, 0x00577e80; 0x0062b34c
            SetErrorMsgAtCursor(tmp);                    // 0x0058e810
            return 0;
        }
        CXStr attrVal;
        if (!GetAttrValueStr(CXStr("item"), attrVal)) {   // 0x0058c1b0; 0x0062acbc
            SetErrorMsgAtCursor(CXStr("Schema error - Expecting a item"));            // 0x0058e810; 0x0062b32c
            return 0;
        }
        if (Schema.FindItem(elementName, attrVal)) {    // 0x00591730
            CXStr tmp;
            tmp.PrintString("Schema error - Duplicate item %s", (char*)attrVal);       // 0x00578110, 0x00577e80; 0x0062b308
            SetErrorMsgAtCursor(tmp);                    // 0x0058e810
            return 0;
        }
        if (!Schema.AddItem(elementName, attrVal)) {    // 0x005918b0
            CXStr tmp;
            tmp.PrintString("Schema error - Couldn't add item %s", (char*)attrVal);       // 0x00578110, 0x00577e80; 0x0062b2e4
            SetErrorMsgAtCursor(tmp);                    // 0x0058e810
            return 0;
        }
    }
    return 1;
}
#pragma optimize("", on)
