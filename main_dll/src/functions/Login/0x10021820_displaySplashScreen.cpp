#include "Login.h"
#include <mmsystem.h>
#include <stdlib.h>
#include <wchar.h>
#include "TextStyles.h"

// 0x10021820 -- a splash picture with two lines of text, for 5 seconds or until a key is pressed
void __cdecl displaySplashScreen(const wchar_t *imageName, const wchar_t *firstLine, const wchar_t *secondLine)
{
    bool done = false;
    UIButton *topLine;                  // "Developed by", only over verant.bmp. The lines are made as buttons, for their black background
    UIButton *line1;
    UIButton *line2;
    unsigned int start;

    surface_background(screenSurface, imageName, 0x10);   // 0x1005e1b0
    topLine = 0;
    if (wcscmp(imageName, L"verant.bmp") == 0) {
        topLine = button_create(screenSurface, 0, 0x19, 0, L"black_overlay_big.bmp", L"black_overlay_big.bmp", L"black_overlay_big.bmp");   // 0x1005e1b0
        button_text(topLine, TEXTCOLOR_RED, eqText.strings[SISATEXT_DEVBY], TEXTSIZE_LARGE, 0);   // 0x1007ff60
        line1 = button_create(screenSurface, 0, 0x1a8, 0, L"black_overlay.bmp", L"black_overlay.bmp", L"black_overlay.bmp");   // 0x1005e1b0
        line2 = button_create(screenSurface, 0, 0x1b7, 0, L"black_overlay.bmp", L"black_overlay.bmp", L"black_overlay.bmp");   // 0x1005e1b0
        // the bytes need these two lines in both branches
        button_text(line1, TEXTCOLOR_GRAY, firstLine, 0xe, 0);
        button_text(line2, TEXTCOLOR_GRAY, secondLine, 0xe, 0);
    } else {
        line1 = button_create(screenSurface, 0, 0x1a5, 0, L"black_overlay.bmp", L"black_overlay.bmp", L"black_overlay.bmp");   // 0x1005e1b0
        line2 = button_create(screenSurface, 0, 0x1b3, 0, L"black_overlay.bmp", L"black_overlay.bmp", L"black_overlay.bmp");   // 0x1005e1b0
        button_text(line1, TEXTCOLOR_GRAY, firstLine, 0xe, 0);
        button_text(line2, TEXTCOLOR_GRAY, secondLine, 0xe, 0);
    }
    gfx_update();
    start = timeGetTime();
    while (timeGetTime() - start < 5000 && !done) {
        UIEvent *event = event_get();
        if (event) {
            if (event->type == UIEVENT_KEY)
                done = true;
            free(event);
        }
    }
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    gfx_update();
    cursorVisible = false;   // 0x1005e174
    button_destroy(line1);
    button_destroy(line2);
    if (topLine)
        button_destroy(topLine);
    event_clear(0);
}
