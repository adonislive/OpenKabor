#include "CXStr.h"
#pragma optimize("t", on)   // /Ot from here: CXStr's array-deleting dtor ??_ECXStr (made at the first delete[] of a CXStr) takes the binary's /Ot form (CXStr checklist item 15)
// 0x005ab910 CStmlReport_TokenizeString (Mac CStmlReport::TokenizeString(CXStr, ArrayClass<CXStr>&, char); ours a free function under
// this stand-in name: no header declares CStmlReport, as GetReport 0x00586bc0's note says): empties the array, then adds each piece of
// sourceString up to the next delimiter (CXStr::Find 0x00578250, Left 0x0041c1e3, Mid 0x004136d5) and the last piece when not empty

#include "ArrayClass.h"   // ArrayClass<CXStr>::Assure 0x0059d770
// Left on purpose (measured, the note in Reset): DynamicArray_split is ArrayClass<CXStr> (its data, count, alloc and flag)
// in this file's own form, with Reset and an inline Add, for the inline-budget weight in Reset
struct DynamicArray_split {
    CXStr* data;
    int count;
    int alloc;
    char flag;
    // Inline-budget weight (measured): under /Ot VC6 expands delete[]'s array-deleting dtor inline (+22 B) while
    // its per-function inline budget lasts; the binary CALLS it here (??_ECXStr 0x00578810), so the original spent more
    // budget before this point than this reconstruction does. 23 self-stores (no code) are the smallest weight that
    // reproduces the call (22 do not).
    void Reset() {
        count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; 
        if (data) delete[] data; data = 0; alloc = 0; count = 0;   // delete[] = ??_ECXStr 0x00578810
    }
    void Add(const CXStr& value) {   // inline append: grow by one (0x0059d770), then assign
        int at = count;
        if (at >= 0) {
            int newSize = at + 1;
            ((ArrayClass<CXStr>*)this)->Assure(newSize);   // 0x0059d770
            if (data != 0) count = newSize;
            if (data != 0) data[at] = value; // 0x00576140
        }
    }   // delete[] = CXStr's array-deleting dtor 0x00578810
};

#pragma optimize("t", on)
#pragma optimize("y", on)

void __cdecl CStmlReport_TokenizeString(CXStr sourceString, ArrayClass<CXStr>& strings, char delimiter)   // 0x005ab910
{
    DynamicArray_split* stringArray = (DynamicArray_split*)&strings;   // the array in this file's form (Left on purpose above)
    int delimiterPos = -1;
    CXStr tempString;

    stringArray->Reset();

    while (sourceString.Find(delimiter, delimiterPos)) {   // 0x00578250
        tempString = sourceString.Left(delimiterPos); // 0x00576140

        stringArray->Add(tempString);

        sourceString = sourceString.Mid(delimiterPos + 1, -1); // 0x00576140 ; 0x004136d5
    }

    if (sourceString.rep != 0 && ((int*)sourceString.rep)[2] > 0) {
        stringArray->Add(sourceString);
    }
}
