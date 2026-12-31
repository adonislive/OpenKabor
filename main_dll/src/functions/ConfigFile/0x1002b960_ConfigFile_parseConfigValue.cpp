#include <ctype.h>
#include <stdlib.h>
#include "ConfigFile.h"

// 0x1002b960 -- the number at the start of text, 0 when there is none. Only digits count. Mistake of the DLL: more than 15 of them don't fit its buffer
int ConfigFile::parseConfigValue(const char *text)
{
    char number[0x10];
    int i = 0;

    while (isdigit(*text))
        number[i++] = *text++;
    number[i] = 0;
    return atol(number);
}
