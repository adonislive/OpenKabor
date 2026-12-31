
// 0x0057e440 CStaticTextTemplate::SetText
// (on the real class -- was the stand-in CStaticText_t::g_0x0057e440 with its own pad to the text at +0x58)
#include "Interlocked.h"

#include "CXStr.h"
#include "CStaticTextTemplate.h"

#pragma optimize("t", on)
CXStr CStaticTextTemplate::SetText(CXStr text)
{
    Text = text;   // 0x00576140
    return Text;
}
#pragma optimize("", on)
