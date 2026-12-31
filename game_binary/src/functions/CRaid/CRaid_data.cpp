// CRaid_data.cpp -- CRaid's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x0063d618 .data zero-fill, 4 bytes to the next named address; _g_0x0063d618; reached at 1 address(es); from 0x0049cfcf, 0x0049d2c2, 0x0049d377, 0x0049d680 ...
#pragma bss_seg(".datz$0063d618")
extern "C" { char g_0x0063d618[4]; }   // 0x0063d618 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_CRaidAddRaidMemberFindOpenIndexReturn1[48] = "CRaid::AddRaidMember - FindOpenIndex return -1\0"; }   // 0x00602340 .data, 48 B no definition of ours covered (after _g_0x00602330); text 'CRaid::AddRaidMember - FindOpenIndex return -1'; typed (text)
