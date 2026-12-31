class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b4ca0 CParamButtonDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3098): CParamClass's part (0x005b25c0), then the ten
// animation ids from the stream; then GetStreamSize 0x005b4c90



#pragma optimize("t", on)
#include "CParamButtonDrawTemplate.h"
void CParamButtonDrawTemplate::ReadFromStream(CMemoryStream& stream)   // 0x005b4ca0
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    Normal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    Pressed = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    Flyby = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    Disabled = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    PressedFlyby = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    NormalDecal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    PressedDecal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    FlybyDecal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    DisabledDecal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    PressedFlybyDecal = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    CParamButtonDrawTemplate::GetStreamSize(); // 0x005b4c90
}
#pragma optimize("", on)
