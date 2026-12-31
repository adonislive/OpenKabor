// 0x00590030 CXMLSOMDocumentBase::ValidateSchemaDefinition -- the Schema section: its attributes, then each element / simple type
#pragma optimize("ty", on)

#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
extern char strings_Int[];   // 0x0062ad10 (the block; uses below at offsets into it)
extern "C" unsigned char strings_EverQuestDataTypes[];   // 0x0062ad68
extern "C" char strings_SchemaErrorExpectingElementTypeXsdSimple[];   // 0x0062b258





// GetAttrValueStr(CXStr) 0x0058c030 called with its CXStr result's address taken from the call's return register, as the
// original does; no C++ spelling of the real by-value call tried gives that (7 tried: the comparand is pushed
// before the call or the temp is re-addressed), so this call keeps its stand-in signature (void* sret, CXStr) -- since the
// A group through a re-typed member pointer on the real name, so the reference links
#pragma optimize("", on)   // (placement): XmlAttr in the default state, so its dtor's copy is the binary's /Os form (0x00402247)
// Left on purpose (measured): XmlAttr is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) the file does not compile (C2664: 'CXStr::CXStr(int,int,unsigned char)' : cannot convert parameter 1 from 'class CXM).
// It also carries inline member bodies that this function's code expands.
struct XmlAttr {                       // the by-value result temp (destructible)
    int rep;
    XmlAttr(CXMLSOMDocumentBase* doc, const char* attrName, CXStr*& out)
    {
        out = (doc->*(CXStr* (CXMLSOMDocumentBase::*)(void*, CXStr))(CXStr (CXMLSOMDocumentBase::*)(CXStr))&CXMLSOMDocumentBase::GetAttrValueStr)(this, CXStr(attrName));   // 0x0058c030 (the stand-in call form kept, the real name spelled: overload selected, then re-typed)
    }
    ~XmlAttr()
    {
        if (rep) ((CXStr*)this)->FreeRep(rep);   // 0x00575dc0
        rep = 0;
    }
};
#pragma optimize("ty", on)   // back on after it
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable {
    char pad[0x1c];
    HashTable(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum here (4) and dsumE in Element() (16) = dead reads, which set the inline budget: Element() and its HashTable(int)s inline, all 6 of ArrayClass2.h's inits declined into the out-of-line copy as in the original (grid HashTable 0/4/8 x Element 0-24: only 4/16 identical)
};

// Left on purpose: Element is CXMLSOMNode with its ctor written out inline on the look-alike arrays above, as this function builds
// the node (the shared CXMLSOMNode ctor is out of line, 0x0058b490); fields as CXMLSOMNode.h.
struct Element {
    int NodeType;
    volatile int Name;
    int Value;
    HashTable Attributes;
    HashTable Children;
    int SourceFile;
    int SourceLine;
    int RefCount;
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00
    Element() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    { int dsumE = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15];
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};



// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 864 bytes, not 832.
bool CXMLSOMDocumentBase::ValidateSchemaDefinition()   // 0x00590030
{
    if (!CursorFind(CXStr("Schema"))) {      // 0x0058bed0; 0x0062ace0
        ErrorMsg = "Expected a Schema section";              // 0x00576190; 0x0062acc4
        return 0;
    }
    int m1;
    {
        CXStr* ret;
        XmlAttr text(this, (const char*)(strings_EverQuestDataTypes + 48), ret);   // 0x0062ad98
        m1 = ((*ret) == strings_EverQuestDataTypes + 32) == 0;   // 0x00576cc0; 0x0062ad88
    }
    if (m1) {
        ErrorMsg = strings_SchemaErrorExpectingElementTypeXsdSimple + 108;              // 0x00576190; 0x0062b2c4
        return 0;
    }
    int m2;
    {
        CXStr* ret;
        XmlAttr text(this, (const char*)(strings_EverQuestDataTypes + 20), ret);   // 0x0062ad7c
        m2 = ((*ret) == strings_EverQuestDataTypes) == 0;   // 0x00576cc0; 0x0062ad68
    }
    if (m2) {
        ErrorMsg = strings_SchemaErrorExpectingElementTypeXsdSimple + 68;              // 0x00576190; 0x0062b29c
        return 0;
    }
    if (CursorPush() != 0) {                            // 0x0058bbd0
        char hasSibling;
        do {
        // Left on purpose (measured, see the note above): the cursor and its node through int*
        int* cur = (int*)&Cursor();     // 0x0058b510
        if (*cur == 0) {
            Element* e = new Element();
            *cur = (int)e;
            e->RefCount = 1;
        }
        int* sub = (int*)*cur;
        if (((CXMLSOMNode*)sub)->NodeType == 0) {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* cur2 = (int*)&Cursor();     // 0x0058b510
            if (*cur2 == 0) {
                Element* e = new Element();
                *cur2 = (int)e;
                e->RefCount = 1;
            }
            int node2 = *cur2;
            if (((CXMLSOMNode*)node2)->Name == (unsigned char*)(strings_Int + 4)) {   // 0x00576cc0; 0x0062ad14
                if (ValidateSchemaElementType() == 0) return 0;   // 0x0058edc0
            } else {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur3 = (int*)&Cursor();     // 0x0058b510
                if (*cur3 == 0) {
                    Element* e = new Element();
                    *cur3 = (int)e;
                    e->RefCount = 1;
                }
                int node3 = *cur3;
                if (((CXMLSOMNode*)node3)->Name == (unsigned char*)(strings_SchemaErrorExpectingElementTypeXsdSimple + 52)) {   // 0x00576cc0; 0x0062b28c
                    if (ValidateSchemaSimpleType() == 0) return 0;    // 0x0058fd40
                } else {
                    SetErrorMsgAtCursor(CXStr(strings_SchemaErrorExpectingElementTypeXsdSimple));   // 0x0058e810; 0x0062b258
                    return 0;
                }
            }
        }
        hasSibling = CursorNextSibling();          // 0x0058bdd0
        } while (hasSibling != 0);
    }
    return 1;
}
#pragma optimize("", on)
