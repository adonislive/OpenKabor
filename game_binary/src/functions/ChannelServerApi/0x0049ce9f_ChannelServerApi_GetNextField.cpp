
// 0x0049ce9f ChannelServerApi_GetNextField
// Mac (__ZN16ChannelServerApi12GetNextFieldEPciPS0_c), PPC (GetNextField__16ChannelServerApiFPciPPcc) and MMOBUGS's list
// (EQClasses.cpp:3077, __cdecl) have it as a static member of ChannelServerApi; ours was the free function
// ChannelServerApi_GetNextField. It copies the next delim-separated field of *src_ptr to dest.
// __cdecl, 4 stack params: char* dest, int max_len, char** src_ptr, char delim
// EBP frame, callee-saved EBX/ESI/EDI


#include <ctype.h>  // isspace (the real C runtime header)
#include "ChannelServerApi.h"
int __cdecl ChannelServerApi::GetNextField(char* dest, int max_len, char** src_ptr, char delim) {   // 0x0049ce9f
    char* end = dest + max_len - 1;
    char* dst = dest;
    char* src = *src_ptr;

    while (isspace((signed char)*src)) src++;  // 0x005c85cc

    if (*src == '"') {
        char c;
        while ((c = *++src) != '"' && c != 0) {
            if (dst != end) *dst++ = c;
        }
        if (*src == '"') src++;
    }

    char d = delim;
    char character = *src;
    while (character != 0 && character != '\n' && character != '\r' && character != d) {
        if (dst != end) *dst++ = character;
        src++;
        character = *src;
    }

    *dst = 0;
    if (*src == d) src++;
    *src_ptr = src;

    while (dst > dest) {
        if (!isspace((signed char)dst[-1])) break;  // 0x005c85cc
        dst--;
        *dst = 0;
    }

    return (int)(dst - dest);
}
