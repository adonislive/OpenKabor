#include "CXStr.h"
#pragma optimize("t", on)   // /Ot from here: CXStr's array-deleting dtor ??_ECXStr (made at the first delete[] of a CXStr) takes the binary's /Ot form (CXStr checklist item 15)
#include "Interlocked.h"

// 0x005abac0 CStmlReport_CreateReport (Mac, MMOBUGS EQClasses.h:4288 static CStmlReport* CreateReport(CXStr); ours a free function under
// this stand-in name, returning int: no header declares CStmlReport, as GetReport 0x00586bc0's note says): splits str at its commas
// (CStmlReport_TokenizeString 0x005ab910) and upper-cases a copy of the first piece (SetUpperCase 0x00577f00); returns 0 either way
// Left on purpose (measured): StrArray is a local copy of ArrayClass<CXStr> (the twin 0x005ab910 fills it as DynamicArray_split) for
// its dtor's dead-read knob, which decides where the CXStr array delete is called and where it is inlined. On ArrayClass<CXStr> (~ArrayClass
// has no knob; 4 to 32 dead reads in this function instead) the function is 320 bytes, not 304.
struct StrArray {
    CXStr* data;
    int count;
    int alloc;
    char flag;
    StrArray() { flag = 1; data = 0; count = 0; alloc = 0; }
    ~StrArray() {
        int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12];   // inline-cost knob (dead reads, DCE'd): the count == 0 path calls ??_ECXStr, the other inlines it, as in the original
        if (data)
            delete[] data;   // 0x00578810
        data = 0;
        alloc = 0;
        count = 0;
    }
};

#include "ArrayClass.h"
void CStmlReport_TokenizeString(CXStr s, ArrayClass<CXStr>& a, char delim);   // the definer's declaration (0x005ab910)

#pragma optimize("t", on)
int CStmlReport_CreateReport(CXStr str)   // 0x005abac0
{
    StrArray parts;
    CStmlReport_TokenizeString(str, *(ArrayClass<CXStr>*)&parts, ',');   // 0x005ab910 (parts is this file's form of ArrayClass<CXStr>)
    if (parts.count == 0) {
        return 0;
    } else {
        {
            CXStr upper(parts.data[0]);
            upper.SetUpperCase();
        }
        return 0;
    }
}
#pragma optimize("", on)
