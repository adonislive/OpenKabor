#include "Login.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 0x10021eb0 -- the credits, scrolled a pixel at a time, from credits.txt, until they are over, a click or Escape. Mistake of the DLL: their text isn't
// freed
void __cdecl displayCreditsScreen()
{
    bool done = false;
    short y = 0;
    UISurface *image;
    UISurface *view;                    // the picture with the text over it
    UISurface *text;                    // the lines in sight, without the newest
    UIButton *clickArea;                // the whole screen
    FILE *file;

    image = surface_load_cached(L"EQLstart.bmp", 0x10);
    surface_darken(image);
    surface_blit(screenSurface, 0, 0, image, 0, 0, image->width, image->height, 0);   // 0x1005e1b0
    view = surface_create(0x1f4, 0x1de, 0x10);
    text = surface_create(0x1f4, 0x1de, 0x10);
    surface_fillcolor(text, 0xff00ff);   // magenta, which UIBLIT_TRANSPARENT leaves out
    file = fopen(getLocalizedFileName("credits.txt"), "r");
    if (!file) {
        creditsText = OutgoingConvert(eqText.strings[CREDITS_MISSING]);   // 0x1007fb1c, 0x1007ff60
    } else {
        unsigned char mark[3];   // for the UTF-8 mark
        int size;
        int read;

        fseek(file, 0, SEEK_END);
        size = ftell(file);
        fseek(file, 0, SEEK_SET);
        fread(mark, 1, 3, file);
        if (mark[0] != 0xef || mark[1] != 0xbb || mark[2] != 0xbf)
            fseek(file, 0, SEEK_SET);
        creditsText = (char *)malloc(size + 2000);   // 0x1007fb1c
        if (!creditsText) {   // 0x1007fb1c
            creditsText = OutgoingConvert(eqText.strings[CREDITS_MISSING]);   // 0x1007fb1c, 0x1007ff60
        } else {
            memset(creditsText, 0, size + 2000);   // 0x1007fb1c
            read = fread(creditsText, 1, size, file);   // 0x1007fb1c
            creditsText[read] = 0;   // 0x1007fb1c
            creditsText[read + 1] = 0;   // 0x1007fb1c
        }
        fclose(file);
    }
    creditsNext = creditsText;   // 0x1007fb20, 0x1007fb1c
    creditsLinesLeft = -1;   // 0x100585d8
    creditsLineImage = surface_create(0x1f4, 0x14, 0x10);   // 0x1007fb18
    drawNextCreditLine();
    clickArea = button_create_area(screenSurface, 0, 0, 0x280, 0x1e0);   // 0x1005e1b0
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        UIEvent *event;

        surface_blit(view, 0, 0, image, 0x46, 1, 0x1f4, 0x1de, 0);
        surface_blit(view, 0, 0, text, 0, y, 0x1f4, 0x1de - y, UIBLIT_TRANSPARENT);
        if (y)
            surface_blit(view, 0, 0x1de - y, creditsLineImage, 0, 0, 0x1f4, y, UIBLIT_TRANSPARENT);   // 0x1007fb18
        surface_blit(screenSurface, 0x46, 1, view, 0, 0, 0x1f4, 0x1de, 0);   // 0x1005e1b0
        y++;
        if (y >= 0x14) {
            surface_blit(text, 0, 0, text, 0, 0x14, 0x1f4, 0x1ca, 0);
            surface_blit(text, 0, 0x1ca, creditsLineImage, 0, 0, 0x1f4, 0x14, 0);   // 0x1007fb18
            y = 0;
            if (creditsLinesLeft == -1)   // 0x100585d8
                drawNextCreditLine();
            else if (--creditsLinesLeft <= 0)   // 0x100585d8
                done = true;
        }
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == clickArea)
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                break;
            }
            free(event);
        }
    }
    surface_release(view);
    surface_release(image);
    surface_release(text);
    surface_release(creditsLineImage);   // 0x1007fb18
    button_destroy(clickArea);
    cursorVisible = false;   // 0x1005e174
    event_clear(0);
}
