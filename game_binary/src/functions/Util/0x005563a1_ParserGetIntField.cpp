
// 0x005563a1 ParserGetIntField

extern "C" int __cdecl atoi(const char*);
int __cdecl ParserGetNextField(char* destBuffer, int bufferSize, char** parserIndex, char delimiter);   // definer's C++ declaration; 0x00556353

int __cdecl ParserGetIntField(char** parserIndex, char delimiter)   // 0x005563a1
{
    char buffer[0x200];
    buffer[0] = 0;
    ParserGetNextField(buffer, 0x200, parserIndex, delimiter);   // 0x00556353
    return atoi(buffer);
}
