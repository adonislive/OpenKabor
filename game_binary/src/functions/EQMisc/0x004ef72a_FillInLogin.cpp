
// 0x004ef72a FillInLogin (Mac's and PPC's FillInLogin(LoginMsg*, char*, char*, char*): it writes the three strings, each ended by its NUL, into the login message; its one caller is WorldAuthenticate 0x0054c9ac; ours was ConcatenateStringsWithSeparators)
// cdecl, 4 args: (LoginMsg* login, char* sep1, char* sep2, char* sep3)
// strcpy(dest, sep1), len1=strlen(sep1)+1, strcpy(dest+len1, sep2),
// len2=strlen(sep2), strcpy(dest+len1+len2+1, sep3), return 1
// ============================================================

#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "Packets.h"   // LoginMsg
extern "C" int __cdecl FillInLogin(LoginMsg* login, char* sep1, char* sep2, char* sep3)   // 0x004ef72a
{
    strcpy(login->unistring, sep1);  // 0x005c63c0
    int len1 = strlen(sep1) + 1;  // 0x005c69d0
    strcpy(login->unistring + len1, sep2);  // 0x005c63c0
    int len2 = strlen(sep2);  // 0x005c69d0
    strcpy(login->unistring + len1 + len2 + 1, sep3);  // 0x005c63c0
    return 1;
}
