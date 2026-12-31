#include "Hardware.h"
#include <ddraw.h>

// 0x1002fb80 -- DirectDraw calls it for each display adapter: counts them. None of the parameters is used
int WINAPI countGraphicsCard(GUID *guid, char *description, char *name, void *context)
{
    graphicsCardCount++;   // 0x1028cdc8
    return DDENUMRET_OK;
}
