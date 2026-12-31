class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005c0fb0 CParamSuiteDefaults::WriteToStream (Mac, MMOBUGS EQClasses.h:3573): CParamClass's part (0x005b25f0), then the seven ids
// to the stream; then GetStreamSize 0x005c0f10



#pragma optimize("t", on)
#include "CParamSuiteDefaults.h"
void CParamSuiteDefaults::WriteToStream(CMemoryStream& stream)   // 0x005c0fb0
{
    CMemoryStream* dst = &stream;
    CParamClass::WriteToStream(*dst);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)
    *(int*)dst->Cursor = DefaultWindowDrawTemplate; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorDefault; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorResizeNS; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorResizeEW; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorResizeNESW; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorResizeNWSE; dst->Cursor += 4;
    *(int*)dst->Cursor = CursorDrag; dst->Cursor += 4;
    CParamSuiteDefaults::GetStreamSize();   // 0x005c0f10 (qualified = direct)
}
#pragma optimize("", on)
