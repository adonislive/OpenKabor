class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005c0af0 CParamScreen::ReadFromStream (Mac, MMOBUGS EQClasses.h:3350): CParamControl's part (0x005babd0), the four style flags,
// Pieces (CMemoryStream::GetUInt32 0x005c4ec0); then GetStreamSize 0x005c0ac0
#pragma optimize("t", on)
#include "CParamScreen.h"
#include "CMemoryStream.h"

static __forceinline bool rdBool_h(CMemoryStream* buf) {
    if (*buf->Cursor++) return true;
    return false;
}

void CParamScreen::ReadFromStream(CMemoryStream& stream)   // 0x005c0af0
{
    CMemoryStream* buf = &stream;
    CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)
    Style_Titlebar = rdBool_h(buf);
    Style_Closebox = rdBool_h(buf);
    Style_Minimizebox = rdBool_h(buf);
    Style_Sizable = rdBool_h(buf);
    buf->GetUInt32(Pieces);   // 0x005c4ec0
    CParamScreen::GetStreamSize(); // 0x005c0ac0
}
