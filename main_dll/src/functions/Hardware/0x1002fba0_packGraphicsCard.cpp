#include "Hardware.h"
#include "Messages.h"
#include <ddraw.h>

// 0x1002fba0 -- DirectDraw calls it for each display adapter: packs its description, its name and a 0. context isn't used. Mistake of the DLL: guid
// isn't used either, so what it tries is always the default adapter, not this one; and when that fails, the 0 is missing in the message
int WINAPI packGraphicsCard(GUID *guid, char *description, char *name, void *context)
{
    IDirectDraw *draw = 0;

    pack_string(description);
    pack_string(name);
    if (DirectDrawCreate(0, &draw, 0) == DD_OK) {
        graphicsCardZero = 0;   // 0x1028cdc4
        pack_long(graphicsCardZero);   // 0x1028cdc4
    }
    if (draw)
        draw->Release();
    return DDENUMRET_OK;
}
