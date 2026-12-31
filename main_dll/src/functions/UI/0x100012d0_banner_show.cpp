#include "UI.h"

// 0x100012d0 -- shows the banner with a picture, whose file the argument name says, or takes it away when the server sent no text
void __cdecl banner_show(const wchar_t *name)
{
    if (bannerLineCount != 0) {   // 0x1005e034
        if (banner_open(name))
            banner_start_text();
    }
    else
        banner_close();
}
