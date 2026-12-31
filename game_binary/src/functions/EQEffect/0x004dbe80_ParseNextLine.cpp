// COMPILE_FLAGS: /O1
// Test: ParseNextLine (0x004dbe80) - 156B target


#include <string.h>  // strlen (the real C runtime header)
#pragma optimize("y", off)

int __cdecl ParseNextLine(char *sourceText, char *outputBuffer, unsigned int *currentPosition, int maxOutputLength)   // 0x004dbe80
{
    unsigned int outputIndex = 0;
    int parseStatus = 0;
    unsigned int sourceLength = (unsigned int)strlen(sourceText);  // 0x005c69d0
    *outputBuffer = 0;

    if (*currentPosition >= sourceLength)
        return 0;

    while (parseStatus == 0) {
        char currentChar = sourceText[*currentPosition];
        unsigned int nextPosition = *currentPosition + 1;
        *currentPosition = nextPosition;

        if (currentChar == 0) {
            parseStatus = 2;
            break;
        }

        if (currentChar == '\n' || currentChar == '\r') {
            parseStatus = 1;
            if (nextPosition < sourceLength)
                break;
            parseStatus = 2;
        }
        else {
            if (currentChar == '@')
                currentChar += 0xe7;
            outputBuffer[outputIndex] = currentChar;
            outputIndex++;
            if (outputIndex >= (unsigned int)(maxOutputLength - 1))
                parseStatus = 1;
            if (*currentPosition >= sourceLength) {
                parseStatus = 2;
                break;
            }
        }
        if (parseStatus != 0)
            break;
    }

    outputBuffer[outputIndex] = 0;
    if (parseStatus == 2)
        return 0;
    return sourceText[*currentPosition] != 0;
}
