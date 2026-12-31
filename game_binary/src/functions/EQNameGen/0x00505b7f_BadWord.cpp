extern char g_BadWordFilter;   // 0x0078c0c8
extern int g_0x0078c44c; // best guess: bad_word_list__

// 0x00505b7f BadWord
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" char* __cdecl strlwr(char*);
extern "C" char* __cdecl strstr(const char*, const char*);

char __cdecl BadWord(char* str, int len)   // 0x00505b7f
{
    char buf[32];

    if (len > 31)
        return 0;

    strcpy(buf, str);
    strlwr(buf);

    for (int i = 0; i < g_0x0078c44c; i++) {
        if (strstr(buf, (char*)&g_BadWordFilter + i * 0x20))   // 0x0078c0c8
            return 1;
    }
    return 0;
}
