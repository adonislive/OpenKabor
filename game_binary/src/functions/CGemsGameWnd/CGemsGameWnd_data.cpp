// CGemsGameWnd_data.cpp -- CGemsGameWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_ChsDat[8] = "chs.dat"; }   // 0x005fd160 .data, 8 B no definition of ours covered (after ?g_0x005fd154@@3PADA); typed (text; the 1 address-like word was text)
