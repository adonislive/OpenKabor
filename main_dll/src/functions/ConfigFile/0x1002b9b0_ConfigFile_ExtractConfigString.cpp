#include "ConfigFile.h"

// 0x1002b9b0 -- copies the next text in quotation marks to value and returns the place after it; 0 when none comes before the "}", and also when the "}"
// stands right after the text
const char *ConfigFile::ExtractConfigString(const char *text, char *value)
{
    char *to = value;

    while (*text != '}' && *text != '{' && *text != '"')
        text++;
    if (*text++ == '"') {
        while (*text != '}') {
            *to++ = *text;
            if (*text == '}' || *text == '"') {   // never a '}' here; the DLL asks all the same
                text++;
                to[-1] = 0;
                return *text != '}' ? text : 0;
            }
            text++;
        }
    }
    return 0;
}
