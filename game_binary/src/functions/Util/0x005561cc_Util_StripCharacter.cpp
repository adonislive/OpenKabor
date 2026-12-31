
// 0x005561cc Util_StripCharacter
void __cdecl Util_StripCharacter(char* buf, char character)   // 0x005561cc
{
    char* src = buf;
    char* dst = buf;
    while (*src != 0) {
        if (*src != character) {
            *dst = *src;
            dst++;
        }
        src++;
    }
    *dst = 0;
}
