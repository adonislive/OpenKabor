// CXMLDataPtr::operator= (0x005aa090) -- unless it is the same object: drops its reference to its data (deleting the data at count 0),
// takes the other's IsLeaf and data and adds a reference
// (MMOBUGS EQClasses.h:4803 CXMLDataPtr& operator=(const CXMLDataPtr&))
#pragma optimize("t", on)
#include "CXMLDataPtr.h"

CXMLDataPtr& CXMLDataPtr::operator=(const CXMLDataPtr& source)   // 0x005aa090
{
    CXMLData*& obj = Data;
    if (this != &source) {
        if (obj) {
            obj->RefCount--;
            if (obj->RefCount == 0) {
                delete obj;
                obj = 0;
            }
        }
        IsLeaf = source.IsLeaf;
        obj = source.Data;
        if (obj)
            obj->RefCount++;
    }
    return *this;
}
