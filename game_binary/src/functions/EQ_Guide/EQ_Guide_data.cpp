// EQ_Guide_data.cpp -- EQ_Guide's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data strings (DSTR): the bytes are the binary's, up to and including the NUL.
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char strings_ItemLoreBmp[248] = "ItemLore.bmp\0" "\0" "\0" "\0" "%s  %s\0" "\0" "rolled up.\0" "\0" "unrolled.\0" "\0" "\0" "The Note is \0" "\0" "\0" "\0" "closed.\0" "open.\0" "\0" "\0" "The Book is \0" "\0" "\0" "\0" "Capacity: %d    Size Capacity: %s\0" "\0" "\0" "WT: %4.1f    Weight Reduction: %d%%\0" "Container: CLOSED.\0" "\0" "Container: OPEN.\0" "\0" "\0" "\0" "Deity:\0" "\0" "Race:  ALL\0" "\0" "RACE:  NONE\0" " VAH\0" "\0" "\0"; }   // 0x005fecec .data, 248 B no definition of ours covered (after ?g_0x005fece4@@3PADA); typed (text)
