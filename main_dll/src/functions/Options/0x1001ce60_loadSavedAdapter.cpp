#include <stdio.h>
#include "Options.h"

// 0x1001ce60 -- looks for the display adapter that eqdevice.txt names and chooses it. Returns false without that file, or when no adapter has that
// description
bool __cdecl loadSavedAdapter()
{
    FILE *file;
    short i;

    file = fopen("eqdevice.txt", "r");
    if (file) {
        fread(savedAdapter, 0x100, 1, file);   // 0x100676e8
        fclose(file);
        for (i = 0; i < adapterCount; i++) {   // 0x1006796c
            if (wcsicmp(savedAdapter, adapterDescriptions[i]) == 0) {   // 0x100676e8, 0x100678e8
                chosenAdapter = i;   // 0x10067968
                return true;
            }
        }
    }
    return false;
}