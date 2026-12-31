#include <stdlib.h>
#include <wchar.h>
#include "UI.h"

// 0x10003770 -- closes the text that showWaitDialog shows
void __cdecl closeWaitDialog()
{
    textbox_destroy(waitText);   // 0x1005e0dc
    dialog_pop();
}
