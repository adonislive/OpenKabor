#include <string.h>
#include "Registration.h"

// 0x10031110 -- makes a text ready to be sent: no spaces at its start and end, and one '+' for each run of spaces between.
// Mistake of the DLL: for a text of spaces only it looks at the byte before the text, and clears it when that is a '+'
void __cdecl trimAndEncodeSpaces(char *text)
{
    int length = strlen(text);
    if (length == 0)
        return;
    while (text[0] == ' ') {
        for (int i = 0; i < length; i++)
            text[i] = text[i + 1];
        length--;
    }
    for (int i = 0; i < length; i++) {
        if (text[i] == ' ') {
            while (text[i + 1] == ' ') {
                for (int j = i + 1; j < length; j++)
                    text[j] = text[j + 1];
                length--;
            }
            text[i] = '+';
        }
    }
    if (text[length - 1] == '+')
        text[length - 1] = 0;
}
