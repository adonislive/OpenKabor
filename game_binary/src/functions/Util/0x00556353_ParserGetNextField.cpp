
// 0x00556353 ParserGetNextField
// __cdecl, no SEH, 4 params
// parses chars until \0, \n, \r, or delimiter; writes to buffer with size limit

int __cdecl ParserGetNextField(char* destBuffer, int bufferSize, char** cursor, char delimiter)   // 0x00556353
{
    char* destPtr = destBuffer;
    char* limit = destBuffer + bufferSize - 1;
    char* sourcePtr = *cursor;
    char c;
    while ((c = *sourcePtr) != 0 && c != '\n' && c != '\r' && c != delimiter) {
        if (destPtr != limit) {
            *destPtr = c;
            destPtr++;
        }
        sourcePtr++;
    }
    *destPtr = 0;
    if (*sourcePtr == delimiter) sourcePtr++;
    *cursor = sourcePtr;
    return (int)(destPtr - destBuffer);
}
