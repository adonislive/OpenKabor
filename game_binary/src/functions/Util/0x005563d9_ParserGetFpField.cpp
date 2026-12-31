
// 0x005563d9 ParserGetFpField

extern "C" double __cdecl atof(const char*);
int __cdecl ParserGetNextField(char* destBuffer, int bufferSize, char** parserIndex, char delimiter);   // definer's C++ declaration; 0x00556353

double __cdecl ParserGetFpField(char** parserIndex, char delimiter)   // 0x005563d9
{
    char buffer[0x200];
    buffer[0] = 0;
    ParserGetNextField(buffer, 0x200, parserIndex, delimiter);   // 0x00556353
    return atof(buffer);
}
