class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005c0f20 CParamSuiteDefaults::ReadFromStream (Mac, MMOBUGS EQClasses.h:3572): CParamClass's part (0x005b25c0), then the seven
// ids from the stream; then GetStreamSize 0x005c0f10

#pragma optimize("t", on)



#include "CParamSuiteDefaults.h"
void CParamSuiteDefaults::ReadFromStream(CMemoryStream& stream)   // 0x005c0f20
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    DefaultWindowDrawTemplate = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorDefault = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorResizeNS = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorResizeEW = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorResizeNESW = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorResizeNWSE = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CursorDrag = *(int*)ds->Cursor;
    ds->Cursor += 4;
    CParamSuiteDefaults::GetStreamSize();   // 0x005c0f10 (qualified = direct)
}
#pragma optimize("", on)
