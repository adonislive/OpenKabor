// ArrayClass2<CXStr>::operator= (0x005924b0) -- copies the other array's strings
#pragma optimize("t", on)
#include "CXStr.h"
#include "ArrayClass2.h"


template<> ArrayClass2<CXStr>& ArrayClass2<CXStr>::operator=(const ArrayClass2<CXStr>& other)   // 0x005924b0
{
    if (this != &other) {
        Assure(0);                                  // 0x00578880
        if (this->Pages != 0)
            this->Count = 0;
        if (other.Count != 0) {
            Assure(other.Count);                   // 0x00578880
            if (this->Valid) {
                for (int i = 0; i < other.Count; i++) {
                    this->Pages[i >> this->PageShift][i & this->PageMask] = (   // CXStr::operator=(const CXStr&) 0x00576140
                        other.Pages[i >> other.PageShift][i & other.PageMask]);
                }
            }
            this->Count = other.Count;
        }
    }
    return *this;
}
#pragma optimize("", on)
