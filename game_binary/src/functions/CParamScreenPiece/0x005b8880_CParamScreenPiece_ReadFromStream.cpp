class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005b8880 CParamScreenPiece::ReadFromStream (Mac, MMOBUGS EQClasses.h:3366): CParamClass's part (0x005b25c0), ScreenID
// (CMemoryStream::GetString 0x005a9330), Font, RelativePosition, Location, Size, the five flags, the four offsets, Text, TextColor; then
// GetStreamSize 0x005b8820
// Source shape: the flags read as `*ds->Cursor++ ? '\1' : '\0'`, not `!= 0`





#pragma optimize("t", on)

#include "CParamScreenPiece.h"
#include "CMemoryStream.h"
void CParamScreenPiece::ReadFromStream(CMemoryStream& stream)   // 0x005b8880
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    ds->GetString(ScreenID); // 0x005a9330

    Font = *(int*)(ds)->Cursor;
    ds->Cursor += 4;

    RelativePosition = *ds->Cursor++ ? '\1' : '\0';

    Location.ReadFromStream(*ds);
    Size.ReadFromStream(*ds);

    AutoStretch = *ds->Cursor++ ? '\1' : '\0';
    TopAnchorToTop = *ds->Cursor++ ? '\1' : '\0';
    LeftAnchorToLeft = *ds->Cursor++ ? '\1' : '\0';
    BottomAnchorToTop = *ds->Cursor++ ? '\1' : '\0';
    RightAnchorToLeft = *ds->Cursor++ ? '\1' : '\0';

    TopAnchorOffset = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    BottomAnchorOffset = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    LeftAnchorOffset = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    RightAnchorOffset = *(int*)(ds)->Cursor;
    ds->Cursor += 4;

    ds->GetString(Text); // 0x005a9330

    TextColor.ReadFromStream(*ds);

    CParamScreenPiece::GetStreamSize(); // 0x005b8820
}
#pragma optimize("", on)
