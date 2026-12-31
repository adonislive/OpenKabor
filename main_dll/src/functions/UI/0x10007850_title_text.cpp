#include "UI.h"

// 0x10007850 title_text (our name, after its error text) -- draws a picture on a surface, most often a screen's title: its middle x pixels right of
// the screen's middle, its top at y. A picture that is missing ends the program
void __cdecl title_text(UISurface *surface, const wchar_t *name, int x, int y)
{
    UISurface *image;

    image = surface_load_cached(name, 0x10);
    if (image == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_TITLE_TEXT_FAILED], name);   // 0x1007ff60
        return;
    }
    surface_blit(surface, x - image->width / 2 + 0x140, y, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
    surface_release(image);
}
