extern int g_0x0062ae90;
// 0x0058e8d0 CXMLSOMDocumentBase::ValidateSchemaSimpleTypeNode -- one simple type (an enumeration): name, base, values
// member function, 1 stack parameter (the CXMLSOMSimpleType&). Inline SEH (/Ot), 4 CXStr locals.
#include "Interlocked.h"




#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }



bool CXMLSOMDocumentBase::ValidateSchemaSimpleTypeNode(CXMLSOMSimpleType& type)   // 0x0058e8d0
{
    CXMLSOMSimpleType* p = &type;
    if (!GetAttrValueStr(CXStr("name"), p->Name)) {   // 0x0060fc38
        SetErrorMsgAtCursor(CXStr("Schema error - Expecting xsd:simpleType to have name attribute"));   // 0x0062b084
        return 0;
    }
    if ((char)p->Name.GetChar(0) != 0x45) {
        SetErrorMsgAtCursor(CXStr("Schema error - Due to GenStream.exe limitations, xsd:simpleType name attribute must start with E"));   // 0x0062b020
        return 0;
    }
    if (!CursorPush()) {
        SetErrorMsgAtCursor(CXStr("Schema error - Expecting <xsd:restriction>"));   // 0x0062aff4
        return 0;
    }
    if (!GetAttrValueStr(CXStr("base"), p->Base)) {   // 0x0062afec
        SetErrorMsgAtCursor(CXStr("Schema error - Expecting <xsd:restriction> to have base="));   // 0x0062afb0
        return 0;
    }
    if (p->Base.operator==((unsigned char*)"xsd:string") == 0) {   // 0x0062afa4
        SetErrorMsgAtCursor(CXStr("Schema error - <xsd:restriction base=\"xsd:string\"> is the only accepted type"));   // 0x0062af54
        return 0;
    }
    if (!CursorPush()) {
        SetErrorMsgAtCursor(CXStr("Schema error - Expecting <xsd:enumeration>"));   // 0x0062af28
        return 0;
    }

    CXStr enumName;
    enumName = p->Name;   // CXStr::operator=(const CXStr&) 0x00576140
    enumName += "None";   // CXStr::operator+=(const char*) 0x00577310; 0x00608e04
    ArrayClass2<CXStr>* enumCollection = &p->EnumValues;   // the enumeration values
    enumCollection->SetElementIdx(enumCollection->Count, enumName);   // 0x005787b0
    do {
        CXMLSOMCursor* item = &Cursor();   // 0x0058b510
        if (item->Node.Node == 0) {
            void* obj = CXMLSOMNode::operator new(0x50);   // 0x00591b00
            CXMLSOMNode* n = obj ? ::new (obj) CXMLSOMNode : 0; // 0x0058b490
            item->Node.Node = n;
            n->RefCount = 1;
        }
        CXMLSOMNode* it = item->Node.Node;
        {
            CXStr enumElementType = it->Name;
            if (enumElementType.operator==((unsigned char*)"xsd:enumeration") == 0) {   // 0x0062af18
                SetErrorMsgAtCursor(CXStr("Schema error - Expecting <xsd:enumeration value=\"val\">"));   // 0x0062aed8
                return 0;
            }
            CXStr enumValue;
            if (!GetAttrValueStr(CXStr("value"), enumValue)) {   // 0x0062af10
                SetErrorMsgAtCursor(CXStr("Schema error - Expecting <xsd:enumeration value=\"val\">"));   // 0x0062aed8
                return 0;
            }
            enumValue.StripAll(0x20);
            int idx = enumCollection->Count;
            if (idx >= 0) {
                enumCollection->Assure(idx + 1);   // 0x00578880
                if (enumCollection->Valid) enumCollection->Count = idx + 1;
                if (enumCollection->Valid) {
                    enumCollection->GetElementRefIdx(idx) = enumValue;   // 0x00591cd0, 0x00576140
                }
            }
            if (p->EnumValues.Count > 0x100) {
                SetErrorMsgAtCursor(CXStr("Schema error - <xsd:enumeration value=\"val\"> limited to 256 values"));   // 0x0062ae94
                return 0;
            }
        }
    } while (CursorNextSibling());

    CXStr defaultValue;
    defaultValue = p->Name;   // CXStr::operator=(const CXStr&) 0x00576140
    defaultValue += (const char*)&g_0x0062ae90;   // CXStr::operator+=(const char*) 0x00577310
    int idx2 = enumCollection->Count;
    if (idx2 >= 0) {
        enumCollection->Assure(idx2 + 1);   // 0x00578880
        if (enumCollection->Valid) enumCollection->Count = idx2 + 1;
        if (enumCollection->Valid) {
            enumCollection->Pages[idx2 >> enumCollection->PageShift][idx2 & enumCollection->PageMask] = defaultValue;   // CXStr::operator=(const CXStr&) 0x00576140
        }
    }
    CursorPop();
    CursorPop();
    return 1;
}
#pragma optimize("", on)
