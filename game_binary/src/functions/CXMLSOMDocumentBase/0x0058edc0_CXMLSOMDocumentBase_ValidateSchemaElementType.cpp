// 0x0058edc0 CXMLSOMDocumentBase::ValidateSchemaElementType -- one element type: its elements, super type and attributes
// Left on purpose: this file's own CXStr / CXMLSOMDocumentBase / ArrayClass2 declarations stay, with the headers' field names
// (the notes below say why each).
#include "Interlocked.h"
// Left on purpose (measured): this file's own CXStr, with the members it uses named as CXStr.h; with CXStr.h in its place the object's first code section is 3312 bytes, not 3088.
class CXStr {                   // this file's CXStr: the members CXStr.h declares, as declared there (its dtor's three
public:                         // dead reads are inline cost only; the shared CXStr.h has none: 77 bytes more)
    int rep;
    void FreeRep(int r);                  // 0x00575dc0
    operator char*() const;               // 0x00577e80
    CXStr& operator=(const CXStr& o);     // 0x00576140
    int operator==(unsigned char* s) const;   // 0x00576cc0
    int PrintString(const char* fmt, ...);    // 0x00578110
    CXStr() : rep(0) {}
    CXStr(const char* s);        // out-of-line -> 0x00575f30
    CXStr(const CXStr& src) throw() {
        int d = src.rep;
        if (d) {
            int zero;
            int* volatile vp = (int*)d;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    ~CXStr() {
        int d1, d2, d3;
        d1 = rep; d2 = rep; d3 = rep;
        if (rep) { FreeRep(rep); rep = 0; } else { rep = 0; }
    }
};
// Left on purpose (measured): a local copy; ArrayClass2.h brings in CXStr.h, which clashes with this file's own CXStr
// copy: on the real header the file does not compile ('CXStr' : 'class' type redefinition).
template <class T> class ArrayClass2 {   // this file's view of ArrayClass2.h (its members as declared there)
public:
    void SetElementIdx(int index, const T& element);
    void Init(int pageSize);   // declaration only: the compiler-generated copy 0x00592840 (compiler_generated.txt)
    ArrayClass2() { ((ArrayClass2<CXStr>*)this)->Init(0x20); }   // ArrayClass2.h's inline default ctor; its init the CXStr copy 0x00592840 for every element type, as the stand-ins called it
    ~ArrayClass2();   // <CXStr>: 0x0058a260 (compiler_generated.txt) -- declared only
    int PageSize; int PageMask; int PageShift; T** Pages; int Count; int PageCount; char Valid;   // ArrayClass2.h's fields (0x1c bytes), so a member of this type is the real object
};
#include "CXMLSOMNodePtr.h"   // the real class
class CXMLSOMCursor;
class CXMLSOMElement;
class CXMLSOMAttributeType;
class CXMLSOMElementType;
class CXMLSOMSimpleType;
// Left on purpose (measured): this file's own CXMLSOMSchema, with the members it uses named as CXMLSOMSchema.h; with CXMLSOMSchema.h in its place the file does not compile (C2011: 'CXStr': 'class' type redefinition).
class CXMLSOMSchema {           // this file's view of CXMLSOMSchema.h, with its fields
public:
    bool FindElementType(CXStr name);                       // 0x005915a0
    ArrayClass2<CXMLSOMSimpleType>  SimpleTypes;            // +0x00 the simple types
    ArrayClass2<CXMLSOMElementType> ElementTypes;           // +0x1C the element types
};
// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with the members it uses named as CXMLSOMDocumentBase.h; with CXMLSOMDocumentBase.h in its place the file does not compile (C2011: 'CXStr': 'class' type redefinition).
class CXMLSOMDocumentBase {     // this file's view of CXMLSOMDocumentBase.h (its members as declared there)
public:
    CXMLSOMCursor& Cursor();                                // 0x0058b510
    bool CursorPush();                                      // 0x0058bbd0
    bool CursorPop();                                       // 0x0058bda0
    bool CursorNextSibling();                               // 0x0058bdd0
    bool GetAttrValueStr(CXStr name, CXStr& value);         // 0x0058c1b0
    bool GetAttrValueInt(CXStr name, int& value);           // 0x0058c320
    void SetErrorMsgAtCursor(CXStr msg);                    // 0x0058e810
protected:
    bool ValidateSchemaElementType();                       // 0x0058edc0
public:
    virtual ~CXMLSOMDocumentBase();                         // +0x00 the vtable (CXMLSOMDocumentBase.h)
    CXMLSOMNodePtr             Root;                        // +0x04 the root
    ArrayClass2<CXMLSOMCursor> CursorStack;                 // +0x08 the cursor stack
    ArrayClass2<CXMLSOMCursor> Unknown24;                   // +0x24 unknown: only the dtor touches it
    CXMLSOMSchema              Schema;                      // +0x40 the schema
};
// Left on purpose (measured): this file's own CXMLSOMElement, with the members it uses named as CXMLSOMElement.h; with CXMLSOMElement.h in its place the file does not compile (C2011: 'CXStr': 'class' type redefinition).
class CXMLSOMElement {   // the real class Name, so this file's
public:                  // out-of-line dtor copy is ??1CXMLSOMElement (0x0058fb50) like 0x005932e0's -- one copy, not two
    CXStr Name;            // 0x00
    CXStr Type;            // 0x04
    CXStr TypeClass;             // 0x08
    CXStr TypeItem;             // 0x0c
    int   MinOccurs;       // 0x10
    int   MaxOccurs;       // 0x14
    CXStr DefaultValue;    // 0x18
    char  IsInternal;        // 0x1c
    char  Unknown1D;             // 0x1d
    char  Unknown1E;             // 0x1e
    CXStr Unknown20;             // 0x20
    CXStr Unknown24;             // 0x24
    CXStr Unknown28;             // 0x28
    CXMLSOMElement() { MinOccurs = -1; MaxOccurs = -1; IsInternal = 0; Unknown1D = 0; Unknown1E = 0; }
    ~CXMLSOMElement();     // inline, defined at the end of the file (0x0058fb50): its copy then follows XmlElement's, as eqgame
};

// Left on purpose (measured): this file's own CXMLSOMAttributeType, with the members it uses named as CXMLSOMAttributeType.h; with CXMLSOMAttributeType.h in its place the file does not compile (C2011: 'CXStr': 'class' type redefinition).
class CXMLSOMAttributeType {   // the real class Name; dtor copy 0x0058fc70
public:
    CXStr Name;            // 0x00
    CXStr Type;            // 0x04
    CXStr Unknown08;             // 0x08
    CXStr Unknown0C;             // 0x0c
    CXStr Unknown10;             // 0x10
    ~CXMLSOMAttributeType();   // inline, defined at the end of the file (0x0058fc70)
};


typedef ArrayClass2<CXMLSOMAttributeType> AttrTable;   // (placement): the real class (~ArrayClass2<CXMLSOMAttributeType> 0x00591cf0; was struct AttrTable: HashTable, whose copy was the unplaced jmp ??1AttrTable)

typedef ArrayClass2<CXMLSOMElement> ElemTable;   // (placement): the real class (~ArrayClass2<CXMLSOMElement> 0x00591d60; was struct ElemTable: HashTable, whose copy was the unplaced jmp ??1ElemTable)

typedef ArrayClass2<CXStr> EnumTable;   // (placement): the real class, so the unwind calls ~ArrayClass2<CXStr> 0x0058a260 as the original's does (was struct EnumTable: HashTable, whose inline dtor called Reset at the same address and whose copy was the unplaced jmp ??1EnumTable)

// Left on purpose (measured): XmlNode is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) the file does not compile (C2011: 'CXStr' : 'class' type redefinition).
struct XmlNode {
    int NodeType;
    CXStr Name;        // 0x4
    CXStr Value;       // 0x8
    char pad_c[0x44 - 0xc];
    CXStr SourceFile;     // 0x44
    int SourceLine;       // 0x48
};

// Left on purpose: XmlNodeRef is CXMLSOMNodePtr (the cursor's node pointer) as this file reads it: its node is this file's XmlNode, which
// stays (CXMLSOMNode.h brings CXStr.h, which clashes with this file's measured local CXStr: see the note on XmlNode), so CXMLSOMNodePtr's
// CXMLSOMNode* does not fit it (measured: as CXMLSOMNodePtr the file does not compile, C2440).
struct XmlNodeRef {
    XmlNode* Node;
};



// the element views (dtors as their headers declare them) and ~ArrayClass2 inline for the three element
// types, in ArrayClass2.h's Reset form, under "t": the main still calls the three (0x00591cf0 / 0x00591d60 / 0x0058a260, their
// copies from here = the binary's), and XmlElement's out-of-line dtor copy (the EH unwind's) expands them with each page's
// vector deleting dtor called, as the binary's ~CXMLSOMElementType 0x0058f9d0 (was 262 B: the view declared ~ArrayClass2 only)
#pragma optimize("t", on)
template<> inline ArrayClass2<CXMLSOMAttributeType>::~ArrayClass2()   // 0x00591cf0
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    ::operator delete(Pages);
    Pages = 0; PageCount = 0; Count = 0;
}
template<> inline ArrayClass2<CXMLSOMElement>::~ArrayClass2()   // 0x00591d60
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0; PageCount = 0; Count = 0;
}
template<> inline ArrayClass2<CXStr>::~ArrayClass2()   // 0x0058a260
{
    int k0 = ((int*)this)[0], k1 = ((int*)this)[1], k2 = ((int*)this)[2], k3 = ((int*)this)[3], k4 = ((int*)this)[4], k5 = ((int*)this)[5], k6 = ((int*)this)[6];   // dead reads at distinct addresses = inline cost only: without them the copy also expands ??_ECXStr (405 B); 4 reads of one field: 396 B
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0; PageCount = 0; Count = 0;
}
#pragma optimize("", on)

// Left on purpose (measured): this file's own CXMLSOMElementType, with the members it uses named as CXMLSOMElementType.h; with CXMLSOMElementType.h in its place the file does not compile (C2011: 'CXStr': 'class' type redefinition).
class CXMLSOMElementType {   // the real class name; its dtor copy
public:                      // 0x0058f9d0 is this file's (eqgame: right after this main), 0x0058dc90 now declares it only
    CXStr Name;          // 0x00
    CXStr SuperType;         // 0x04
    AttrTable Attributes;   // 0x08
    ElemTable Elements;     // 0x24
    EnumTable Items;        // 0x40
    CXStr Unknown5C;     // 0x5c
    CXStr Unknown60;        // 0x60
    CXStr Unknown64;       // 0x64
    CXStr SourceFile;     // 0x68
    int SourceLine;            // 0x6c
    CXMLSOMElementType() { SourceLine = -1; }
};


// Left on purpose: this file's CXMLSOMCursorTraverseChildren with its ctor and dtor inline (below), as the original inlines both here
// (CXMLSOMCursorSave.h's class has no ctor and declares the dtor out of line, 0x0058e4b0); fields as CXMLSOMCursorSave.h.
struct CXMLSOMCursorTraverseChildren {   // was XmlScope, the real name, so its pick-any dtor copy is discarded by name
    char Pushed;        // -0x28
    char AtFirstChild;       // -0x27
    CXMLSOMDocumentBase* Document;   // -0x24
    CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d);
    ~CXMLSOMCursorTraverseChildren();
};

inline CXMLSOMCursorTraverseChildren::CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d) { Document = d; Pushed = d->CursorPush(); AtFirstChild = 1; }   // 0x0058bbd0
inline CXMLSOMCursorTraverseChildren::~CXMLSOMCursorTraverseChildren() { if (Pushed) Document->CursorPop(); }   // 0x0058bda0
#pragma optimize("ty", on)
bool CXMLSOMDocumentBase::ValidateSchemaElementType()   // 0x0058edc0
{
    CXMLSOMElementType elementType;

    if (!GetAttrValueStr(CXStr("name"), elementType.Name)) {   // 0x0060fc38
        SetErrorMsgAtCursor(CXStr("Schema error - Expecting name = \"value\""));   // 0x0062b230
        return 0;
    }

    if (Schema.FindElementType(elementType.Name)) {          // 0x005915a0
        CXStr errStr;
        errStr.PrintString("Schema error - Duplicate name %s", (char*)elementType.Name);   // 0x00578110, 0x00577e80; 0x0062b20c
        SetErrorMsgAtCursor(errStr);
        return 0;
    }

    {
    CXMLSOMCursorTraverseChildren sc(this);

    while (1) {
        if (!sc.Pushed) break;
        if (sc.AtFirstChild) {
            sc.AtFirstChild = 0;
        } else {
            char nx = CursorNextSibling(); if (nx == 0) break;
        }
        XmlNodeRef* ci = (XmlNodeRef*)&Cursor();   // 0x0058b510
        ((CXMLSOMNodePtr*)ci)->Assure();   // 0x0058b250
        XmlNode* node = ci->Node;
        if (node->NodeType != 0) continue;

        ci = (XmlNodeRef*)&Cursor();   // 0x0058b510
        ((CXMLSOMNodePtr*)ci)->Assure();   // 0x0058b250
        node = ci->Node;
        CXStr currentElement = node->Name;

        if ((currentElement == (unsigned char*)"element")) {   // 0x0062ad54
            // "element"
            CXMLSOMElement elem;

            if (!GetAttrValueStr(CXStr("name"), elem.Name)   // 0x0060fc38
                || !GetAttrValueStr(CXStr("type"), elem.Type)) {   // 0x00612abc
                SetErrorMsgAtCursor(CXStr("Schema error - Expecting name = \"value\" type = \"value\""));   // 0x0062b18c
                return 0;
            }
            {
                if (!GetAttrValueInt(CXStr("minOccurs"), elem.MinOccurs)) elem.MinOccurs = 1;   // 0x0062ad34
                if (!GetAttrValueInt(CXStr("maxOccurs"), elem.MaxOccurs)) elem.MaxOccurs = 1;   // 0x0062ad28
                {
                    CXStr scopeStr;
                    if (GetAttrValueStr(CXStr("scope"), scopeStr)) {   // 0x0062ad4c
                        if (!(scopeStr == (unsigned char*)"internal")) {   // 0x0062ad40
                            CXStr errStr;
                            errStr.PrintString("Schema error - illegal scope value, expected 'internal' %s", (char*)scopeStr);   // 0x00578110, 0x00577e80; 0x0062b1c4
                            SetErrorMsgAtCursor(errStr);
                            return 0;
                        }
                        elem.IsInternal = 1;
                    }
                }
                if (CursorPush()) {
                    XmlNodeRef* dp = (XmlNodeRef*)&Cursor();   // 0x0058b510
                    ((CXMLSOMNodePtr*)dp)->Assure();   // 0x0058b250
                    XmlNode* dn = dp->Node;
                    if ((dn->Name == (unsigned char*)"default")) {   // 0x0062ad20
                        XmlNodeRef* dp2 = (XmlNodeRef*)&Cursor();   // 0x0058b510
                        ((CXMLSOMNodePtr*)dp2)->Assure();   // 0x0058b250
                        XmlNode* dn2 = dp2->Node;
                        elem.DefaultValue = dn2->Value;      // 0x00576140
                    }
                    CursorPop();
                }
                elementType.Elements.SetElementIdx(elementType.Elements.Count, *(CXMLSOMElement*)&elem);   // 0x005925c0
            }
        } else if ((currentElement == (unsigned char*)"superType")) {   // 0x0062ad5c
            // "superType"
            if (!GetAttrValueStr(CXStr("type"), elementType.SuperType)) {   // 0x00612abc
                SetErrorMsgAtCursor(CXStr("Schema error - Expecting type = \"value\""));   // 0x0062b164
                return 0;
            }
            {
                if (CursorPush()) {
                    SetErrorMsgAtCursor(CXStr("Schema error - no sub elements allowed on superType"));   // 0x0062b130
                    return 0;
                }
            }
        } else if ((currentElement == (unsigned char*)"attribute")) {   // 0x0062b200
            // "attribute"
            CXMLSOMAttributeType attr;
            if (!GetAttrValueStr(CXStr("name"), attr.Name)   // 0x0060fc38
                || !GetAttrValueStr(CXStr("type"), attr.Type)) {   // 0x00612abc
                SetErrorMsgAtCursor(CXStr("Schema error - Expecting name = \"value\" type = \"value\""));   // 0x0062b18c
                return 0;
            }
            {
                if (CursorPush()) {
                    SetErrorMsgAtCursor(CXStr("Schema error - no sub elements allowed on attribute"));   // 0x0062b0fc
                    return 0;
                }
                elementType.Attributes.SetElementIdx(elementType.Attributes.Count, *(CXMLSOMAttributeType*)&attr);   // 0x00592530
            }
        } else {
            SetErrorMsgAtCursor(CXStr("Schema error - Expecting element|attribute|superType"));   // 0x0062b0c4
            return 0;
        }
    }

    {
        XmlNodeRef* p = (XmlNodeRef*)&Cursor();   // 0x0058b510
        ((CXMLSOMNodePtr*)p)->Assure();   // 0x0058b250
        XmlNode* pn = p->Node;
        elementType.SourceLine = pn->SourceLine;
        p = (XmlNodeRef*)&Cursor();   // 0x0058b510
        ((CXMLSOMNodePtr*)p)->Assure();   // 0x0058b250
        XmlNode* pn2 = p->Node;
        elementType.SourceFile = pn2->SourceFile;               // 0x00576140
        ArrayClass2<CXMLSOMElementType>* cp = &Schema.ElementTypes;   // the schema's element types
        cp->SetElementIdx(cp->Count, *(CXMLSOMElementType*)&elementType.Name);   // 0x00592d40
    }
    }
    return 1;
}
#pragma optimize("", on)
// the two element dtors (inline, pick any) defined last, under "t" as 0x005932e0 / 0x00593130 define
// them, so this object emits ??1CXMLSOMElement / ??1CXMLSOMAttributeType after ??1XmlElement (eqgame: 0x0058f9d0 <
// 0x0058fb50 < 0x0058fc70) and they are the copies the link keeps (one each)
#pragma optimize("t", on)
inline CXMLSOMElement::~CXMLSOMElement() {}               // 0x0058fb50
inline CXMLSOMAttributeType::~CXMLSOMAttributeType() {}   // 0x0058fc70
#pragma optimize("", on)
