// CXMLDataPtr::SetNewPtr (0x005a92a0) -- drops its reference to its data (deleting the data at count 0), then takes the new data
// with a count of 1
// (Mac, MMOBUGS EQClasses.h:4804 void SetNewPtr(CXMLData*))
#pragma optimize("t", on)
#include "CXMLDataPtr.h"

void CXMLDataPtr::SetNewPtr(CXMLData* data)   // 0x005a92a0
{
    if (Data) {
        Data->RefCount--;
        if (Data->RefCount == 0) {
            delete Data;
            Data = 0;
        }
    }
    Data = data;
    if (data) {
        data->RefCount = 1;
    }
}
