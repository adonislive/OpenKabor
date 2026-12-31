// CXMLSOMDocumentBase.h -- shared class header.
// The XML document object model (XMLSOMDocumentBase.o on the Mac). One virtual: the dtor (vtable 0x005eadfc, one slot:
// the scalar deleting dtor 0x0058e340). Members, types and access from MMOBUGS (EQClasses.h) and the Mac / PPC symbols;
// overloads as the Mac (GetValue / SetValue: CXStr, int, bool, ArrayClass2<CXStr>). Layout from the dtor 0x0058e0b0:
// the root node, the cursor stack (+0x08, Cursor() returns its last element), a second cursor array (+0x24), the schema
// (+0x40), five CXStrs (+0x7C..+0x8C; the error message among them); 0x90 bytes.
#ifndef CXMLSOMDOCUMENTBASE_H
#define CXMLSOMDOCUMENTBASE_H

#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass2.h"
#include "CXMLSOMNodePtr.h"
#include "CXMLSOMCursor.h"
#include "CXMLSOMSchema.h"

class CXMLSOMDocumentBase {                                   // vtable 0x005eadfc
public:
    virtual ~CXMLSOMDocumentBase();                             // 0x0058e0b0
    void  Init();                                               // 0x0058b070
    void  CursorInit();                                         // 0x0058b2f0
    CXMLSOMCursor& Cursor();                                    // 0x0058b510
    CXMLSOMCursor& CursorParent();                              // 0x0058b530
    void  CursorNewChild();                                     // 0x0058b550
    void  CursorNewSibling();                                   // 0x0058b780
    void  CursorSetPtr(CXMLSOMNodePtr ptr);                     // 0x0058b9f0
    bool  CursorPush();                                         // 0x0058bbd0
    bool  CursorPop();                                          // 0x0058bda0
    bool  CursorNextSibling();                                  // 0x0058bdd0
    bool  CursorNextInOrder();                                  // 0x0058be80
    bool  CursorFind(CXStr name);                               // 0x0058bed0
    CXStr GetAttrValueStr(CXStr name);                          // 0x0058c030
    bool  GetAttrValueStr(CXStr name, CXStr& value);            // 0x0058c1b0
    bool  GetAttrValueInt(CXStr name, int& value);              // 0x0058c320
    bool  CursorFieldFind(CXStr name);                          // 0x0058c5a0
    bool  GetValue(CXStr name, CXStr& value);                   // 0x0058c700
    bool  GetValue(CXStr name, int& value);                     // 0x0058c8a0
    bool  GetValue(CXStr name, bool& value);                    // 0x0058c990
    bool  GetValue(CXStr name, ArrayClass2<CXStr>& value);      // 0x0058cec0
    bool  FieldParseClassItem(CXStr field, CXStr& cls, CXStr& item); // 0x0058ca90
    bool  FieldParseItemOfClass(CXStr field, CXStr cls, int& clsIdx, int& itemIdx); // 0x0058cba0
    bool  SetValue(CXStr name, CXStr value);                    // 0x0058d0e0
    bool  SetValue(CXStr name, int value);                      // 0x0058d2b0
    bool  SetValue(CXStr name, bool value);                     // 0x0058d370
    bool  SetValue(CXStr name, const ArrayClass2<CXStr>& value);// 0x0058d440
    int   XMLReadNoValidate(CXStr directoryPath, CXStr defaultPath, CXStr filename);   // 0x0058d640
    bool  XMLRead(CXStr directoryPath, CXStr defaultPath, CXStr filename);   // 0x0058da10 (by value as the Mac and as our code destroys them; MMOBUGS shows CXStr*)
    void  SetErrorMsg(CXStr msg);                               // 0x0058e2a0
    CXStr GetErrorMsg() const;                                  // 0x0058e300
    bool  XMLMerge(CXMLSOMDocumentBase& other);                 // 0x0058e4c0
    void  SetErrorMsgAtLine(CXStr file, int line, CXStr msg);   // 0x0058e770
    void  SetErrorMsgAtCursor(CXStr msg);                       // 0x0058e810
    bool  ValidateData();                                       // 0x00590ce0
    bool  ValidateSchema();                                     // 0x00590b20
protected:
    bool  ValidateDataElements(CXMLSOMElementType& type);       // 0x00590b60
    bool  ValidateSchemaCategories();                           // 0x00590370
    bool  ValidateSchemaDefinition();                           // 0x00590030
    bool  ValidateSchemaElementType();                          // 0x0058edc0
    bool  ValidateSchemaSimpleType();                           // 0x0058fd40
    bool  ValidateSchemaSimpleTypeNode(CXMLSOMSimpleType& type);// 0x0058e8d0
    bool  ValidateSchemaTypeRefs();                             // 0x00590700
    bool  XMLProcessComposite(CXStr directoryPath, CXStr defaultPath);   // 0x0058dc90
public:
    CXMLSOMNodePtr             Root;                            // +0x04 the root (CursorInit starts from it)
    ArrayClass2<CXMLSOMCursor> CursorStack;                     // +0x08 the cursor stack (Cursor() returns its last element; CursorPush / CursorPop)
    ArrayClass2<CXMLSOMCursor> Unknown24;                       // +0x24 unknown: a second cursor array that only the dtor touches; no reader found
    CXMLSOMSchema              Schema;                          // +0x40 the schema (FindElementType, the ValidateSchema* functions)
    char                       Unknown78;                       // +0x78 unknown: a byte Init 0x0058b070 clears; no reader found
    CXStr                      ErrorMsg;                        // +0x7C the error message (SetErrorMsg, GetErrorMsg; Zeal hooks 0x0058e300 and reads +0x7C as ErrorMsg)
    CXStr                      Unknown80;                       // +0x80 unknown: only the dtor touches it; no reader found
    CXStr                      Unknown84;                       // +0x84 unknown: only the dtor touches it; no reader found
    CXStr                      Unknown88;                       // +0x88 unknown: Init stores the string "Param"; no reader found
    CXStr                      Unknown8C;                       // +0x8C unknown: Init stores the string "CParam"; no reader found
};                                                              // 0x90 bytes

#endif // CXMLSOMDOCUMENTBASE_H
