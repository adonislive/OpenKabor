#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "Comms.h"

// 0x1002eda0 -- a text file as a new wide text, for freeMemoryIfNotNull; 0 when it is empty or can't be read. The file is UTF-8, with or without its
// three bytes in front
wchar_t * __cdecl loadTextFileAsWideString(const char *name)
{
    wchar_t *wideText = 0;
    FILE *file = fopen(name, "rb");
    if (file != 0) {
        fseek(file, 0, SEEK_END);
        int size = ftell(file);
        if (size <= 0) {
            fclose(file);
            return 0;
        }
        fseek(file, 0, SEEK_SET);

        unsigned char mark[3];
        fread(mark, 1, 3, file);
        if (mark[0] != 0xef || mark[1] != 0xbb || mark[2] != 0xbf)
            fseek(file, 0, SEEK_SET);

        char *text = (char *)malloc(size + 16);
        if (text == 0) {
            fclose(file);
            return 0;
        }
        text[fread(text, 1, size, file)] = 0;
        fclose(file);
        wideText = _wcsdup(IncommingConvert(text));
        free(text);
    }
    return wideText;
}
