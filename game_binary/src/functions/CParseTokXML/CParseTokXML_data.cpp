// CParseTokXML_data.cpp -- CParseTokXML's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#include "CParseTokXML.h"   // struct EntityEntry
// Pointer-table entries: the entry is a real pointer to the string it points at in the binary; the string
// is defined once under its own address name (no caller spells it; only the entry reaches it). The link resolves each to the binary's value.
extern "C" { extern char strings_Amp[256]; }   // the entity names' text, defined below; 0x0062b6d0
// The entity table GetEntityRef 0x005abd00 searches: struct EntityEntry {const char* name; int character;} (CParseTokXML.h;
// names chosen for this project, not attested), 6 records, the last {0, 0}.
__declspec(selectany) EntityEntry g_0x0062b6a0[6] = {{"lt", '<'}, {"gt", '>'}, {strings_Amp + 12, '"'}, {strings_Amp + 4, '\''}, {strings_Amp, '&'}, {0, 0}};   // 0x0062b6a0 .data, 48 B; 0x0060f870, 0x0062b6a4; from 0x005abd00; typed (struct EntityEntry); 0x0060f86c; 0x0062b6d0
extern "C" { __declspec(selectany) char strings_Amp[256] = "amp\0" "apos\0" "\0" "\0" "\0" "quote\0" "\0" "\0" "TKxmlEof\0" "\0" "\0" "\0" "TKxmlCr\0" "TKxmlTab\0" "\0" "\0" "\0" "TKxmlInt\0" "\0" "\0" "\0" "TKxmlFloat\0" "\0" "TKxmlBool\0" "\0" "\0" "TKxmlString\0" "TKxmlAssign\0" "TKxmlToken\0" "\0" "TKxmlColon\0" "\0" "TKxmlEndProcess\0" "TKxmlStartProcess\0" "\0" "\0" "TKxmlComment\0" "\0" "\0" "\0" "TKxmlEndTagFinal\0" "\0" "\0" "\0" "TKxmlEndTag\0" "TKxmlStartTagFinal\0" "\0" "TKxmlStartTag\0" "\0"; }   // 0x0062b6d0 .data, 256 B (the rest of the old holefill at 0x0062b6a4): the entity names + the TKxml token names; typed (text)
