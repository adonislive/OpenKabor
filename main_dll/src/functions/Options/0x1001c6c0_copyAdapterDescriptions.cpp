#include "Options.h"

// 0x1001c6c0 -- takes over the display adapters' descriptions from eqgame.exe, six at most
void __cdecl copyAdapterDescriptions(GraphicsAdapters *adapters)
{
    short i;

    adapterCount = adapters->count;   // 0x1006796c
    if (adapterCount > 6)   // 0x1006796c
        adapterCount = 6;   // 0x1006796c
    for (i = 0; i < adapterCount; i++) {   // 0x1006796c
        wcscpy(adapterDescriptionTexts[i], IncommingConvert(adapters->names[i]));   // 0x100633e8
        adapterDescriptions[i] = adapterDescriptionTexts[i];   // 0x100678e8, 0x100633e8
    }
}