#include "ServerList.h"

// 0x100275c0 -- the text of the button REGISTER EXPANSION. The argument flags isn't used
const wchar_t * __cdecl getExpansionButtonText(int flags)
{
    return eqText.strings[SISATEXT_CHANGERBUTTON];   // 0x1007ff60
}
