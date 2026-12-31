// 0x005787b0 ArrayClass2<CXStr>::SetElementIdx (Mac's ArrayClass2 template): stores a copy of the string at index, first growing the
// array to index + 1 (Assure 0x00578880) when index is past the end. An explicit specialization; the body works on its typed views.

#include "CXStr.h"
#include "ArrayClass2.h"


#pragma optimize("t", on)
template<> void ArrayClass2<CXStr>::SetElementIdx(int index, const CXStr& element)   // 0x005787b0
{
    if (index >= 0) {
        if (index >= this->Count) {
            int newSize = index + 1;
            Assure(newSize);                            // 0x00578880
            if (this->Valid)
                this->Count = newSize;
        }
        if (this->Valid) {
            CXStr* slot = &this->Pages[index >> this->PageShift][index & this->PageMask];
            *slot = element;                    // 0x00576140
        }
    }
}
#pragma optimize("", on)
