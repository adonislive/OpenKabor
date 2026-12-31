
// 0x00556411 ParserGetStringField
extern "C" char* __cdecl Util_AllocateString(char*);  // 0x0049ce1d; Util_AllocateString
int __cdecl ParserGetNextField(char* destBuffer, int bufferSize, char** parserIndex, char delimiter);   // definer's C++ declaration; 0x00556353

char* __cdecl ParserGetStringField(char** parserIndex, char delimiter)   // 0x00556411
{
    char buffer[0x2000];
    ParserGetNextField(buffer, 0x2000, parserIndex, delimiter);   // 0x00556353
    return Util_AllocateString(buffer);   // 0x0049ce1d
}
