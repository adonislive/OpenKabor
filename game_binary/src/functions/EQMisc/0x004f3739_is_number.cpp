
// 0x004f3739 is_number
// __cdecl, 1 param, EBP frame, ESI callee-saved

extern "C" int __cdecl UTF8_isdigit(char*, int*); // 0x00556124; UTF8_isdigit

// 0x004f3739
int is_number(char* str)
{
    char character = *str;
    if (!character)
        return 0;

    if (character == '+' || character == '-')
        str++;

    int consumed = 0;
    while (*str) {
        if (!UTF8_isdigit(str, &consumed))   // 0x00556124
            return 0;
        str += consumed;
    }

    return 1;
}
