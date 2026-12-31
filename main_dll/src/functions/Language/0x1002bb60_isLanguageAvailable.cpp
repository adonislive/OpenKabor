#include <io.h>
#include <stdio.h>
#include <wchar.h>
#include "Language.h"

// The number at the head of a text file, after the UTF-8 mark if there is one; 0 without the file
static inline int readTextVersion(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file == 0)
        return 0;
    unsigned char mark[3];
    fread(mark, 1, 3, file);
    if (mark[0] != 0xef || mark[1] != 0xbb || mark[2] != 0xbf)
        fseek(file, 0, SEEK_SET);
    int version;
    int count = fwscanf(file, L"%d", &version);
    fclose(file);
    return count != 0 ? version : 0;
}

// 0x1002bb60 -- true when all files of a language are there and its eqtext.txt has the same version as the English one; always true for English
// An if for each file: with one || chain for a language the bytes differ
bool __cdecl isLanguageAvailable(int language)
{
    switch (language) {
    case LANGUAGE_FRENCH:
        if (_access("eqfeart_french.pak", 0) == -1)
            return false;
        if (_access("eqfeart_french2.pak", 0) == -1)
            return false;
        if (_access("fr_loghelp.txt", 0) == -1)
            return false;
        if (_access("fr_chathelp.txt", 0) == -1)
            return false;
        if (_access("fr_s989reg.txt", 0) == -1)
            return false;
        if (_access("fr_license.txt", 0) == -1)
            return false;
        if (_access("fr_credits.txt", 0) == -1)
            return false;
        if (_access("fr_eqnews.txt", 0) == -1)
            return false;
        if (_access("fr_help.txt", 0) == -1)
            return false;
        if (_access("fr_guild.txt", 0) == -1)
            return false;
        if (readTextVersion("fr_eqtext.txt") != readTextVersion("eqtext.txt"))
            return false;
        break;
    case LANGUAGE_GERMAN:
        if (_access("eqfeart_german.pak", 0) == -1)
            return false;
        if (_access("eqfeart_german2.pak", 0) == -1)
            return false;
        if (_access("de_loghelp.txt", 0) == -1)
            return false;
        if (_access("de_chathelp.txt", 0) == -1)
            return false;
        if (_access("de_s989reg.txt", 0) == -1)
            return false;
        if (_access("de_license.txt", 0) == -1)
            return false;
        if (_access("de_credits.txt", 0) == -1)
            return false;
        if (_access("de_eqnews.txt", 0) == -1)
            return false;
        if (_access("de_help.txt", 0) == -1)
            return false;
        if (_access("de_guild.txt", 0) == -1)
            return false;
        if (readTextVersion("de_eqtext.txt") != readTextVersion("eqtext.txt"))
            return false;
        break;
    case LANGUAGE_JAPANESE:
        if (_access("eqfeart_japanese.pak", 0) == -1)
            return false;
        if (_access("eqfeart_japanese2.pak", 0) == -1)
            return false;
        if (_access("ja_loghelp.txt", 0) == -1)
            return false;
        if (_access("ja_chathelp.txt", 0) == -1)
            return false;
        if (_access("ja_s989reg.txt", 0) == -1)
            return false;
        if (_access("ja_license.txt", 0) == -1)
            return false;
        if (_access("ja_credits.txt", 0) == -1)
            return false;
        if (_access("ja_eqnews.txt", 0) == -1)
            return false;
        if (_access("ja_help.txt", 0) == -1)
            return false;
        if (_access("ja_guild.txt", 0) == -1)
            return false;
        if (readTextVersion("ja_eqtext.txt") != readTextVersion("eqtext.txt"))
            return false;
        break;
    case LANGUAGE_KOREAN:
        if (_access("eqfeart_korean.pak", 0) == -1)
            return false;
        if (_access("eqfeart_korean2.pak", 0) == -1)
            return false;
        if (_access("ko_loghelp.txt", 0) == -1)
            return false;
        if (_access("ko_chathelp.txt", 0) == -1)
            return false;
        if (_access("ko_s989reg.txt", 0) == -1)
            return false;
        if (_access("ko_license.txt", 0) == -1)
            return false;
        if (_access("ko_credits.txt", 0) == -1)
            return false;
        if (_access("ko_eqnews.txt", 0) == -1)
            return false;
        if (_access("ko_help.txt", 0) == -1)
            return false;
        if (_access("ko_guild.txt", 0) == -1)
            return false;
        if (readTextVersion("ko_eqtext.txt") != readTextVersion("eqtext.txt"))
            return false;
        break;
    }
    return true;
}