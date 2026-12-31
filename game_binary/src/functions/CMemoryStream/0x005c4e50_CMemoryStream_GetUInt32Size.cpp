#include "CMemoryStream.h"
// 0x005c4e50 CMemoryStream::GetUInt32Size(ArrayClass2<int>&) (Mac, there ArrayClass2<unsigned int>&; static): the array's size in
// the stream, 4 for the count + 4 per value
#pragma optimize("t", on)
int CMemoryStream::GetUInt32Size(ArrayClass2<int>& a) {   // 0x005c4e50
    return a.Count * 4 + 4;
}
#pragma optimize("", on)
