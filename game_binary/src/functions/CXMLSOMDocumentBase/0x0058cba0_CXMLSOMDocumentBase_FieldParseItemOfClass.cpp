#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0058cba0 CXMLSOMDocumentBase::FieldParseItemOfClass (Mac, MMOBUGS bool FieldParseItemOfClass(CXStr, CXStr, int&, int&)): from a
// field ("class:item" or "item") and a class: the schema's element type index of the class and the item's index in a type (GetItemIdx
// 0x005910e0). With a colon (FieldParseClassItem 0x0058ca90), the item in its class when that class is the given one or a type the
// given one derives from (IsDerivedFrom 0x005913e0; the type index is then that class's); without one, the field in the given class's
// type. Returns whether both indexes were found
#include "Interlocked.h"
#pragma optimize("t", on)
#pragma inline_depth(0)
void tu_context_FieldParseItemOfClass(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
#include "CXMLSOMDocumentBase.h"
// Left on purpose (measured): this function's view of CXMLSOMDocumentBase for the schema; the same reads through this->Schema
// (or a self_ / schema local) put this on the stack (a 0x14-byte frame, not 0x10). Its element-type array is the real member.
// Left on purpose (measured, again): the document read through this view, its schema at +0x40 with the real
// member type; through this or a this-typed local (also a CXMLSOMSchema* local) the function spills this and 36 lines change.
struct XMLManager {
    char pad_00[0x40];
    CXMLSOMSchema Schema;     // +0x40 CXMLSOMDocumentBase::Schema
    CXMLSOMElementType* bucket(int hash) {
        return &Schema.ElementTypes.Pages[hash >> Schema.ElementTypes.PageShift][Schema.ElementTypes.PageMask & hash];
    }
};
bool CXMLSOMDocumentBase::FieldParseItemOfClass(CXStr field, CXStr cls, int& clsIdx, int& itemIdx)   // 0x0058cba0
{
    XMLManager* const self_ = (XMLManager*)this;
    *(unsigned int*)&itemIdx = 0xffffffff;
    int idx0 = ((CXMLSOMSchema*)&self_->Schema)->GetElementTypeIdx(cls);   // 0x005911a0
    *(unsigned int*)&clsIdx = idx0;
    if (idx0 < 0)
        return 0;
    CXStr parsedPath, parsedKey;
    bool parsed = FieldParseClassItem(field, parsedPath, parsedKey);   // 0x0058ca90
    if (parsed) {
        if (parsedPath == cls) {
            CXMLSOMElementType* he = self_->bucket((int)*(unsigned int*)&clsIdx);
            *(unsigned int*)&itemIdx = he->GetItemIdx(parsedKey);   // 0x005910e0
        } else if (((CXMLSOMSchema*)(&self_->Schema))->IsDerivedFrom(*(CXStr*)&cls, parsedPath)) {   // 0x005913e0
            unsigned int h = ((CXMLSOMSchema*)&self_->Schema)->GetElementTypeIdx(parsedPath);   // 0x005911a0
            *(unsigned int*)&clsIdx = h;
            CXMLSOMElementType* he = self_->bucket((int)h);
            *(unsigned int*)&itemIdx = he->GetItemIdx(parsedKey);   // 0x005910e0
        }
    } else {
        CXMLSOMElementType* he = self_->bucket((int)*(unsigned int*)&clsIdx);
        *(unsigned int*)&itemIdx = he->GetItemIdx(field);   // 0x005910e0
    }
    if ((int)*(unsigned int*)&clsIdx >= 0 && (int)*(unsigned int*)&itemIdx >= 0)
        return 1;
    return 0;
}
