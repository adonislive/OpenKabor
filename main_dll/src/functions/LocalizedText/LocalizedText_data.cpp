// COMPILE_FLAGS: /O2
// LocalizedText: the languages' names, text files and short names. No code uses these; in the DLL their characters stand right after them.
#include <stddef.h>
#include "LocalizedText.h"

char *g_0x100597a8 = "ERROR: String not found.";         // 0x100597a8: eqgame's StringTable has the same text
wchar_t *g_0x100597ac[7] = {                             // 0x100597ac: the languages
    L"english", L"korean", L"chinese-traditional", L"japanese", L"german", L"french", L"chinese-simplified"
};
int g_0x100597c8 = 7;                                    // 0x100597c8: how many there are
wchar_t *g_0x100597cc[7] = {                             // 0x100597cc: their text files
    L"eqfestr_en.txt", L"eqfestr_ko.txt", L"eqfestr_cn.txt", L"eqfestr_ja.txt", L"eqfestr_de.txt", L"eqfestr_fr.txt", L"eqfestr_zh.txt"
};
wchar_t *g_0x100597e8[7] = {                             // 0x100597e8: their short names
    L"en", L"ko", L"cn", L"ja", L"de", L"fr", L"zh"
};
