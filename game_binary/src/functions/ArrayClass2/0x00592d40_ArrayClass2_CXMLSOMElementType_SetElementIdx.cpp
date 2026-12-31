#pragma optimize("t", on)
// 0x00592d40 ArrayClass2<CXMLSOMElementType>::SetElementIdx (ArrayClass2.h's member): element type elementIndex takes a copy of the
// element (past the count: Assure 0x00592b00 to elementIndex + 1, then the count). CXMLSOMElementType's operator= (Mac) is inline
// here: the name and super type, the attributes (ArrayClass2<CXMLSOMAttributeType>'s operator= inline: Assure 0x00593130, each by
// CXMLSOMAttributeType::operator= 0x00592f90), the elements (Assure 0x005932e0, each by CXMLSOMElement::operator= 0x00593040), the
// strings (0x00592f70, Assure 0x00578880, each by CXStr::operator= 0x00576140) and four more strings; ValidateSchemaElementType
// 0x0058edc0 adds the schema's element types with it
// Source shape: compiled /Os (no pragma), as eqgame

#include "CXStr.h"
#include "CXMLSOMElementType.h"
#include "CXMLSOMAttributeType.h"
#include "CXMLSOMElement.h"
#include "ArrayClass2.h"
struct HashTbl2 { void resizeHashTable(int newSize); };   // 0x00592f70; definer's declaration (?resizeHashTable@HashTbl2@@QAEXH@Z)
template<> void ArrayClass2<CXMLSOMElementType>::SetElementIdx(int elementIndex, const CXMLSOMElementType& element)   // 0x00592d40
{
    CXMLSOMElementType* sourceElement = (CXMLSOMElementType*)&element;
    if (elementIndex >= 0) {
        if (elementIndex >= this->Count) {
            Assure(elementIndex + 1);               // 0x00592b00
            if (this->Valid == 0)
                return;
            this->Count = elementIndex + 1;
        }
        if (this->Valid != 0) {
            CXMLSOMElementType* targetElement = &this->Pages[elementIndex >> this->PageShift][elementIndex & this->PageMask];
            targetElement->Name = sourceElement->Name;   // CXStr::operator=(const CXStr&) 0x00576140
            targetElement->SuperType = sourceElement->SuperType;   // CXStr::operator=(const CXStr&) 0x00576140

            // ---- the attributes (CXMLSOMAttributeType, 0x14) ----
            ArrayClass2<CXMLSOMAttributeType>* srcA = &sourceElement->Attributes;
            ArrayClass2<CXMLSOMAttributeType>* dstA = &targetElement->Attributes;
            if (dstA != srcA) {
                dstA->Assure(0);   // 0x00593130
                if (dstA->Pages != 0)
                    dstA->Count = 0;
                if (srcA->Count != 0) {
                    dstA->Assure(srcA->Count);   // 0x00593130
                    if (dstA->Valid) {
                        int i = 0;
                        if (srcA->Count > 0) {
                            do {
                                dstA->Pages[i >> dstA->PageShift][i & dstA->PageMask] =
                                    srcA->Pages[i >> srcA->PageShift][i & srcA->PageMask];   // 0x00592f90
                                i++;
                            } while (i < srcA->Count);
                        }
                    }
                    dstA->Count = srcA->Count;
                }
            }

            // ---- the elements (CXMLSOMElement, 0x2c) ----
            ArrayClass2<CXMLSOMElement>* srcB = &sourceElement->Elements;
            ArrayClass2<CXMLSOMElement>* dstB = &targetElement->Elements;
            if (dstB != srcB) {
                dstB->Assure(0);   // 0x005932e0
                if (dstB->Pages != 0)
                    dstB->Count = 0;
                if (srcB->Count != 0) {
                    dstB->Assure(srcB->Count);   // 0x005932e0
                    if (dstB->Valid) {
                        int i = 0;
                        if (srcB->Count > 0) {
                            do {
                                dstB->Pages[i >> dstB->PageShift][i & dstB->PageMask] =
                                    srcB->Pages[i >> srcB->PageShift][i & srcB->PageMask];   // 0x00593040
                                i++;
                            } while (i < srcB->Count);
                        }
                    }
                    dstB->Count = srcB->Count;
                }
            }

            // ---- the strings (+0x40) ----
            ArrayClass2<CXStr>* srcC = &sourceElement->Items;
            ArrayClass2<CXStr>* dstC = &targetElement->Items;
            if (dstC != srcC) {
                ((HashTbl2*)(dstC))->resizeHashTable(0);   // 0x00592f70
                if (srcC->Count != 0) {
                    dstC->Assure(srcC->Count);   // 0x00578880
                    if (dstC->Valid) {
                        int i = 0;
                        if (srcC->Count > 0) {
                            do {
                                dstC->GetElementRefIdx(i) = srcC->GetElementRefIdx(i);   // 0x00591cd0 (folded with <CXMLSOMNodePtr>'s), 0x00576140
                                i++;
                            } while (i < srcC->Count);
                        }
                    }
                    dstC->Count = srcC->Count;
                }
            }

            targetElement->Unknown5C = sourceElement->Unknown5C;   // CXStr::operator=(const CXStr&) 0x00576140
            targetElement->Unknown60 = sourceElement->Unknown60;   // CXStr::operator=(const CXStr&) 0x00576140
            targetElement->Unknown64 = sourceElement->Unknown64;   // CXStr::operator=(const CXStr&) 0x00576140
            targetElement->SourceFile = sourceElement->SourceFile;   // CXStr::operator=(const CXStr&) 0x00576140
            targetElement->SourceLine = sourceElement->SourceLine;
        }
    }
}
