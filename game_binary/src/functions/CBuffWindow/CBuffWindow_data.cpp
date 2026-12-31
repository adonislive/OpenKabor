// CBuffWindow_data.cpp -- CBuffWindow's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
extern "C" { __declspec(selectany) char strings_ASpellIcons[20] = "A_SpellIcons\0" "\0" "\0" "\0" " %s"; }   // 0x005fb6f4 .data, 72 bytes to the next named address; _strings_ASpellIcons (0x005fb6f4); from 0x00408d3a, 0x00423331, 0x0043412e; typed (text)
