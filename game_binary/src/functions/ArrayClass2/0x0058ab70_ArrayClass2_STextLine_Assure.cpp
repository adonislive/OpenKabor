// Left on purpose: ArrayClass2<STextLine>::Assure (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STextLine has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x0058ab70 ArrayClass2<STextLine>::Assure (Mac Assure(int)), on the stand-in HashTabOfHE28b::resizeHashTableForNewIndex: grows a
// text line array (0x1C-byte lines) to hold newCapacity lines; AddNewTextLine 0x005812d0, SetElementIdx 0x0058a460, operator=
// 0x0058a9c0 and STable::operator= 0x0058a610 call it. STextLine's destructor 0x00589460 is defined here as HE28b's


#pragma optimize("t", on)

struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: destructor 0x00584200
// Left on purpose (measured): the line's elements as ArrayClass.h's fields (data / count / alloc / flag) without ArrayClass's
// dtor: ~HE28b (0x00589460) frees them without ArrayClass's null test, as eqgame. With an ArrayClass<StyledTextElement_2d0> member
// this object's vector deleting dtor ??_EHE28b is 0x60 bytes instead of 0x90.
struct ElementArray_ab70 { StyledTextElement_2d0* data; int count; int alloc; char flag; };
struct HE28b {   // the text line (STextLine, 0x1c) under its fold names: its elements, then the line's three ints
    ElementArray_ab70 Elements;   // +0x00
    int f10;                                      // +0x10
    int f14;                                      // +0x14
    int f18;                                      // +0x18
    HE28b();
    ~HE28b();
};
// 0x00589460's body (its HE28b name) inline here, its out-of-line copy made where written
// ("t" as the definer); the ordinary definer STextLine/0x00589460 retired
// Left on purpose: defined on the file-local stand-in -- see the note at the top.
inline HE28b::~HE28b()   // 0x00589460
{
    delete[] Elements.data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
    Elements.data = 0;
    Elements.alloc = 0;
    Elements.count = 0;
}

// Left on purpose: HashTabOfHE28b is ArrayClass2<STextLine>, the stand-in this file's function is defined on
// (?resizeHashTableForNewIndex@HashTabOfHE28b@@QAEXI@Z, name_va.txt); AddNewTextLine 0x005812d0 calls it under that name (see the note at the top).
struct HashTabOfHE28b {
    int PageSize;          // ArrayClass2.h's field names
    unsigned int PageMask;
    int PageShift;
    HE28b** Pages;
    int Count;
    int PageCount;
    char Valid;

    void resizeHashTableForNewIndex(unsigned int newCapacity);
};

// 0x0058ab70
void HashTabOfHE28b::resizeHashTableForNewIndex(unsigned int newCapacity)
{
    if (this->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;

    int requiredBuckets = ((int)(newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        HE28b** newBucketArray = (HE28b**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int currentBucketCount = this->PageCount;
            if (currentBucketCount < requiredBuckets) {
                HE28b** newSlot = newBucketArray + currentBucketCount;
                while (currentBucketCount < requiredBuckets) {
                    HE28b* newBucket = new HE28b[this->PageSize];
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        this->Valid = 0;
                        break;
                    }
                    currentBucketCount++;
                    newSlot++;
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBucketArray;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0)
        return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            HE28b* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
