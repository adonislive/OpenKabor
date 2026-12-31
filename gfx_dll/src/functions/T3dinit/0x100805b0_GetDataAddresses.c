/* 0x100805b0 GetDataAddresses: gives the library's record of globals (T3dglob.h) to a program that knows the password. When text is "~*RPE",
   `data` gets the record's address and the version and build date are written over text, which must have room for 60 characters.
   With another text `data` gets 0. The date and time are the build's own (__DATE__ and __TIME__ in the original). */
#include <stdio.h>
#include <string.h>
#include "T3dglob.h"

void GetDataAddresses(T3DGlobals** data, char* text)
{
    if (strcmp(text, "~*RPE") == 0) {
        sprintf(text, "Version 1.1.39 (DX8)  Last Build Date: %s %s", "Oct  8 2002", "10:34:54");
        *data = &_t3dgGlobals;
    } else {
        *data = NULL;
    }
}
