#include "Hardware.h"
#include "Messages.h"
#include <ddraw.h>

// 0x1002fc00 -- packs how many display adapters there are, then each of them
void __cdecl packGraphicsCards()
{
    graphicsCardCount = 0;   // 0x1028cdc8
    DirectDrawEnumerateA(countGraphicsCard, 0);
    pack_long(graphicsCardCount);   // 0x1028cdc8
    DirectDrawEnumerateA(packGraphicsCard, 0);
}
