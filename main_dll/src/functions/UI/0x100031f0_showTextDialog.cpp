#include <stdlib.h>
#include <wchar.h>
#include "UI.h"

// 0x100031f0 -- shows a text with an OK button. The second argument isn't used
bool __cdecl showTextDialog(const wchar_t *text, int unused)
{
    return showConfirmationDialog(screenSurface, text, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
}
