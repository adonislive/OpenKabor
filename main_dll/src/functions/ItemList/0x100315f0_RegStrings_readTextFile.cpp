#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ItemList.h"
#include "Utf8.h"
#include "Language.h"

// 0x100315f0 -- reads s989reg.txt in the chosen language into new memory, which the caller frees; size gets the length of the text. Returns 1, or 0 when
// there is no file. Mistake of the DLL: it tests the first byte of its new memory, not the pointer, and gives up when that happens to be 0
int RegStrings::readTextFile(wchar_t **text, int *size)
{
    FILE *file = fopen(getLocalizedFileName("s989reg.txt"), "rb");
    if (file == 0 || file == (FILE *)-1)   // fopen never returns -1, but the bytes have the test
        return 0;
    fseek(file, 0, SEEK_END);
    *size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *fileText = (char *)malloc(*size + 1);
    if (*fileText == 0) {                 // as in the DLL: the first byte, not the pointer
        fclose(file);
        return 0;
    }
    fread(fileText, 1, *size, file);
    fclose(file);
    fileText[*size] = 0;
    *text = _wcsdup(IncommingConvert(fileText));
    *size = wcslen(*text);
    free(fileText);
    return 1;
}
