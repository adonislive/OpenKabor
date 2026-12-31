class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b4d50 CParamButtonDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3099): CParamClass's part (0x005b25f0), then the ten
// animation ids to the stream; then GetStreamSize 0x005b4c90



#pragma optimize("t", on)
#include "CParamButtonDrawTemplate.h"
void CParamButtonDrawTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b4d50
{
    CMemoryStream* ds = &stream;
    CParamClass::WriteToStream(*ds);   // 0x005b25f0 (the base-class member CParamClass::WriteToStream, called directly)
    *(int*)(ds)->Cursor = Normal;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = Pressed;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = Flyby;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = Disabled;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = PressedFlyby;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = NormalDecal;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = PressedDecal;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = FlybyDecal;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = DisabledDecal;
    ds->Cursor += 4;
    *(int*)(ds)->Cursor = PressedFlybyDecal;
    ds->Cursor += 4;
    CParamButtonDrawTemplate::GetStreamSize(); // 0x005b4c90
}
#pragma optimize("", on)
