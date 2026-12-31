#include "CXStr.h"
#pragma optimize("t", on)   // /Ot from here: CXStr's array-deleting dtor ??_ECXStr (made at the first delete[] of a CXStr) takes the binary's /Ot form (CXStr checklist item 15)
// 0x005c5150 CXMLSOMDocument::GetValueObjectId(CXStr, CXStr, ArrayClass2<unsigned int>&) (Mac): reads the value's choices
// (CXMLSOMDocumentBase::GetValue 0x0058cec0), then each one's object id in the class (FieldParseItemOfClass 0x005c5ae0) into the
// array (ArrayClass2<int>::SetElementIdx 0x005c5de0, after ArrayClass2<int>::Assure 0x005706f0); on a miss collects every failing choice's error (GetErrorMsg
// 0x0058e300, CXStr::AddCr 0x00578530, CXStr::operator+= 0x005770d0) and sets it (SetErrorMsg 0x0058e2a0)
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
#include "Interlocked.h"
#pragma optimize("t", on)
#include "CXMLSOMDocument.h"
#pragma inline_depth(0)
void tu_context_005c5150(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
struct HTElem {
};
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HT {
    int PageSize;        // 0x00 (ArrayClass2.h's field names)
    int PageMask;        // 0x04
    int PageShift;       // 0x08
    HTElem** Pages;   // 0x0c
    int Count;      // 0x10
    int PageCount;     // 0x14
    int Valid;        // 0x18 -- HashTable is 0x1c bytes
    HT(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; ArrayClass2.h's init, declined into its out-of-line copy here as in the original (no knob: N=0-12 identical, 16+ differ)
    ~HT() {
        char* cp = (char*)Pages;
        int dsum = cp[0]+cp[1]+cp[2]+cp[3]+cp[4]+cp[5]+cp[6]+cp[7]
                 + cp[8]+cp[9]+cp[10]+cp[11]+cp[12]+cp[13]+cp[14]+cp[15]
                 + cp[16]+cp[17]+cp[18]+cp[19]+cp[20]+cp[21]+cp[22]+cp[23];
        int i = 0;
        if (PageCount > 0) {
            do {
                delete[] (CXStr*)(Pages[i]);   // CXStr's vector deleting destructor 0x00578810, flags 3
            } while (++i < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
bool CXMLSOMDocument::GetValueObjectId(CXStr elementName, CXStr collectionName, ArrayClass2<unsigned int>& targetRef)   // 0x005c5150
{
    ArrayClass2<unsigned int>* targetCollection = &targetRef;
    unsigned int choiceData;
    HT choicesHashTable(0x20);
    int choiceIndex;
    if (GetValue(elementName, *(ArrayClass2<CXStr>*)&choicesHashTable) != 0) {   // 0x0058cec0
        // Left on purpose (measured): the unsigned int array called as ArrayClass2<int>, here for Assure
        // 0x005706f0 and below for SetElementIdx 0x005c5de0 (the binary has the int copies); called on the array itself the link leaves
        // ArrayClass2<unsigned int>'s Assure unresolved (T17), and its SetElementIdx (T32).
        ((ArrayClass2<int>*)(targetCollection))->Assure(0);   // 0x005706f0
        if (targetCollection->Pages != 0) targetCollection->Count = 0;
        choiceIndex = 0;
        if (choicesHashTable.Count > 0) {
            do {
                if (FieldParseItemOfClass(((ArrayClass2<CXStr>*)&choicesHashTable)->GetElementRefIdx(choiceIndex),
                                 collectionName, choiceData) != 0) {
                    // Left on purpose (measured): choiceData passed as *(int*)&choiceData, the int the reference
                    // binds to; passed plainly the function keeps its size (0x2e0) but its bytes differ.
                    ((ArrayClass2<int>*)(targetCollection))->SetElementIdx(targetCollection->Count, *(int*)&choiceData);   // 0x005c5de0
                    choiceIndex++;
                } else {
                    goto pathC;
                }
            } while (choiceIndex < choicesHashTable.Count);
        }
        return 1;
    } else {
        return 0;
    }
pathC:
    {
        CXStr errorSchema = GetErrorMsg();                       // 0x0058e300
        while (++choiceIndex < choicesHashTable.Count) {
            if (FieldParseItemOfClass(((ArrayClass2<CXStr>*)&choicesHashTable)->GetElementRefIdx(choiceIndex),
                             collectionName, choiceData) == 0) {
                errorSchema.AddCr(); // 0x00578530
                errorSchema += GetErrorMsg(); // 0x0058e300; 0x005770d0
            }
        }
        SetErrorMsg(errorSchema);                                // 0x0058e2a0
    }
    return 0;
}
#pragma optimize("", on)
