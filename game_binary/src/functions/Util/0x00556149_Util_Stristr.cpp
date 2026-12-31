
// 0x00556149 Util_Stristr
// char* __cdecl Util_Stristr(char* haystack, char* needle)

extern "C" int __cdecl toupper(int);

char* __cdecl Util_Stristr(char* haystack, char* needle)   // 0x00556149
{
    if (*needle == 0) return haystack;

    while (*haystack != 0) {
        char* n = needle;
        char* h = haystack;
        if (toupper((signed char)*n) == toupper((signed char)*h)) {
            do {
                n++;
                if (*n == 0) return haystack;
                h++;
                if (*h == 0) return 0;
            } while (toupper((signed char)*n) == toupper((signed char)*h));
        }
        haystack++;
    }
    return 0;
}
