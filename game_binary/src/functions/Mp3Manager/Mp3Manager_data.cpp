// Mp3Manager_data.cpp -- Mp3Manager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
#pragma data_seg(".data")
extern "C" { __declspec(selectany) unsigned char g_0x006044a0[4] = {0}; }   // 0x006044a0 .data zeros, 4 B no definition of ours covered (after _g_0x0060449c)
#pragma data_seg()
