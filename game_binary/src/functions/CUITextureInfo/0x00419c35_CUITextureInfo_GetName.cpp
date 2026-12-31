#include "Interlocked.h"
// 0x00419c35 CUITextureInfo::GetName
// (on the real class -- was the stand-in stub_0x00419c35::g_0x00419c35(int** out) with the CXStr copy written out;
// the by-value return is the same code, measured)
#include "CUITextureInfo.h"

CXStr CUITextureInfo::GetName() const
{
    return Name;
}
