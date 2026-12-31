// 0x00590700 CXMLSOMDocumentBase::ValidateSchemaTypeRefs -- every element type's attribute types must be known
// The original's mix of inline and out-of-line CXStr copies comes from VC6's inline budget on one CXStr type: the shared CXStr.h is
// included BEFORE the /Ot pragma so this object's out-of-line ~CXStr / copy ctor are the binary's /Os 20 B / 42 B;
// tu_context_00590700 makes the copies non-throwing as the binary's (as 0x0058d2b0). The classes are the real headers.
extern char strings_Int[]; // "int" (.data string, no const -- DC); 0x0062ad10
#include "Interlocked.h"



#include "CXStr.h"
#pragma optimize("t", on)
#include "ArrayClass2.h"   // the element types' and the attributes' arrays (were their fields)
#pragma inline_depth(0)
void tu_context_00590700(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: compiles CXStr's copy ctor out of line first (as 0x0058d2b0)
#pragma inline_depth()
#include "CXMLSOMDocumentBase.h"   // the real class (brings CXMLSOMSchema.h)
#include "CXMLSOMElementType.h"
#include "CXMLSOMElement.h"
bool CXMLSOMDocumentBase::ValidateSchemaTypeRefs()   // 0x00590700
{
    int elementIndex = 0;
    CXMLSOMDocumentBase* xmlDocument = this;
    while (elementIndex < xmlDocument->Schema.ElementTypes.Count) {
        {
            CXMLSOMElementType** pages = xmlDocument->Schema.ElementTypes.Pages;
            int hi = elementIndex >> xmlDocument->Schema.ElementTypes.PageShift;
            int lo = xmlDocument->Schema.ElementTypes.PageMask & elementIndex;
            CXMLSOMElementType* element = pages[hi] + lo;
            CXMLSOMElementType** pe = &element;
            if (element->SuperType.rep && ((int*)element->SuperType.rep)[2] > 0) {
                if (!xmlDocument->Schema.FindElementType(element->SuperType)) {
                    CXStr name;
                    name.PrintString("Schema error - Couldn't find superType %s", (char*)element->SuperType);   // 0x00578110, 0x00577e80; 0x0062b3a4
                    xmlDocument->SetErrorMsgAtLine(name, element->SourceLine, element->SourceFile);   // 0x0058e770
                    return 0;
                }
            }
            int attrIndex = 0;
            if ((*pe)->Elements.Count > 0) {
                do {
                    CXMLSOMElement* attr = (*pe)->Elements.Pages[attrIndex >> (*pe)->Elements.PageShift] + ((*pe)->Elements.PageMask & attrIndex);
                    if ((attr->Type == (unsigned char*)("boolean")) == 0   // 0x0062ace8
                        && (attr->Type == (unsigned char*)(strings_Int)) == 0   // 0x0062ad10
                        && (attr->Type == (unsigned char*)("int64")) == 0   // 0x0062ad08
                        && (attr->Type == (unsigned char*)("float")) == 0   // 0x0062ad00
                        && (attr->Type == (unsigned char*)("string")) == 0   // 0x0062acf8
                        && (attr->Type == (unsigned char*)("BLOB")) == 0) {   // 0x0062acf0
                        xmlDocument->FieldParseClassItem(attr->Type, attr->TypeClass, attr->TypeItem);   // 0x0058ca90
                        int pathEmpty = (attr->TypeClass.rep == 0 || ((int*)attr->TypeClass.rep)[2] == 0);
                        if (pathEmpty
                            && (attr->TypeItem.rep == 0 || ((int*)attr->TypeItem.rep)[2] == 0)) {
                            if (!xmlDocument->Schema.FindElementType(attr->Type)
                                && !xmlDocument->Schema.FindSimpleType(attr->Type)) {
                                CXStr name;
                                name.PrintString("Schema error - Couldn't find type %s", (char*)attr->Type);   // 0x00578110, 0x00577e80; 0x0062b37c
                                xmlDocument->SetErrorMsgAtLine(name, element->SourceLine, element->SourceFile);   // 0x0058e770
                                return 0;
                            }
                        } else {
                            if (!xmlDocument->Schema.FindElementType(attr->TypeClass)
                                || (attr->TypeItem == (unsigned char*)("item")) == 0) {   // 0x0062acbc
                                CXStr name;
                                name.PrintString("Schema error - Couldn't find type %s", (char*)attr->Type);   // 0x00578110, 0x00577e80; 0x0062b37c
                                xmlDocument->SetErrorMsgAtLine(name, element->SourceLine, element->SourceFile);   // 0x0058e770
                                return 0;
                            }
                        }
                    }
                    attrIndex++;
                } while (attrIndex < (*pe)->Elements.Count);
            }
            elementIndex++;
        }
    }
    return 1;
}
#pragma optimize("", on)
