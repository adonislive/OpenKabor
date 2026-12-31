// CParseTokensXML_data.cpp -- CParseTokensXML's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#include "CParseTokXML.h"   // struct TokenEntry
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Pointer-table entries: the entry is a real pointer to the string it points at in the binary; the string
// is defined once under its own address name (no caller spells it; only the entry reaches it). The link resolves each to the binary's value.
extern "C" { extern char strings_Amp[256]; }   // the token names, defined in CParseTokXML_data.cpp; 0x0062b6d0
// The token-name table getXmlTokenName 0x005ac5d0 searches: struct TokenEntry {const char* name; int token;} (CParseTokXML.h;
// names chosen for this project, not attested), 20 records, the last {0, 0}.
extern "C" { __declspec(selectany) TokenEntry g_0x0062b600[20] = {{"TKxmlNone", 0}, {strings_Amp + 240, 1}, {strings_Amp + 220, 2}, {strings_Amp + 208, 3}, {strings_Amp + 188, 4}, {strings_Amp + 172, 5}, {strings_Amp + 152, 6}, {strings_Amp + 136, 7}, {strings_Amp + 124, 8}, {strings_Amp + 112, 9}, {strings_Amp + 100, 10}, {strings_Amp + 88, 11}, {strings_Amp + 76, 12}, {strings_Amp + 64, 13}, {strings_Amp + 52, 14}, {strings_Amp + 40, 15}, {strings_Amp + 32, 16}, {strings_Amp + 20, 17}, {"TKxmlNone", 0}, {0, 0}}; }   // 0x0062b600 .data, 160 B; _g_0x0062b600 (0x0062b604); from 0x005ac5d0; typed (struct TokenEntry); 0x0062b7d0; 0x0062b6d0
