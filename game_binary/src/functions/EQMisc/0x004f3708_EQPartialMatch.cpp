extern "C" unsigned int __cdecl strlen(const char*);  // 0x005c69d0 _strlen (the library_names.h prototype)
extern "C" int __cdecl strnicmp(const char*, const char*, int);

// 0x004f3708 EQPartialMatch
// Mac (__Z14EQPartialMatchPKcS0_) and PPC (EQPartialMatch__FPCcPCc) name it as our code does, a free function; the label said
// CXStr_isStringPrefixMatch, a class it isn't in.
extern "C" int __cdecl EQPartialMatch(const char* inputString, const char* targetString)   // 0x004f3708
{
    if (*inputString != '\0' && *targetString != '\0')
        return strnicmp(inputString, targetString, strlen(inputString)) == 0;  // 0x005c69d0
    return 0;
}
