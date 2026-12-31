#include <string.h>
#include <wchar.h>
#include "LocalizedText.h"
#include "ConfigFile.h"

// 0x10033260 -- turns the texts into real wide texts: they were read with one byte of UTF-8 in each wide character
void LocalizedText::convertTextBufferToWideStrings()
{
    for (int i = 0; i < count; i++) {
        char text[0x400];
        memset(text, 0, sizeof(text));
        for (int n = 0; n < 0x400 && texts[i][n] != 0; n++)
            text[n] = (char)texts[i][n];
        memset(texts[i], 0, sizeof(texts[i]));
        wcscpy(texts[i], IncommingConvert(text));
    }
}
