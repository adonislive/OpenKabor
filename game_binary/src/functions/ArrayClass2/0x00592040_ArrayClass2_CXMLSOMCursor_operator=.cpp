// 0x00592040 ArrayClass2<CXMLSOMCursor>::operator= -- copies the other array's cursors (each node pointer by reference)
#pragma optimize("t", on)
#include "CXMLSOMCursor.h"
#include "CXMLSOMNode.h"
#include "ArrayClass2.h"
template<> ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040
{
    if (this != &other) {
        int zero = 0;
        Assure(zero);                               // 0x00592130
        if (this->Pages != (CXMLSOMCursor**)zero) {
            this->Count = zero;
        }
        int srcSize = other.Count;
        if (srcSize != zero) {
            Assure(srcSize);                        // 0x00592130
            if (this->Valid && other.Count > zero) {
                int bucketIndex = zero;
                do {
                    CXMLSOMCursor* sourceElement = &other.Pages[bucketIndex >> other.PageShift][other.PageMask & bucketIndex];
                    CXMLSOMCursor* destElement = &this->Pages[bucketIndex >> this->PageShift][this->PageMask & bucketIndex];
                    if (destElement != sourceElement) {
                        sourceElement->Node.Assure();  // 0x0058b250
                        CXMLSOMNode* currentObjPtr = destElement->Node.Node;
                        if (currentObjPtr != sourceElement->Node.Node) {
                            if (currentObjPtr != (CXMLSOMNode*)zero) {
                                currentObjPtr->RefCount = currentObjPtr->RefCount - 1;
                                CXMLSOMNode* objToCleanup = destElement->Node.Node;
                                if (objToCleanup->RefCount <= zero && objToCleanup != (CXMLSOMNode*)zero) {
                                    objToCleanup->~CXMLSOMNode();                   // 0x004023da
                                    CXMLSOMNode::operator delete((void*)objToCleanup);  // 0x00591c40
                                }
                            }
                            CXMLSOMNode* newObjPtr = sourceElement->Node.Node;
                            destElement->Node.Node = newObjPtr;
                            if (newObjPtr != (CXMLSOMNode*)zero) {
                                newObjPtr->RefCount++;
                            }
                        }
                    }
                    destElement->ChildIdx = sourceElement->ChildIdx;
                    bucketIndex++;
                } while (bucketIndex < other.Count);
            }
            this->Count = other.Count;
        }
    }
    return *this;
}
#pragma optimize("", on)
