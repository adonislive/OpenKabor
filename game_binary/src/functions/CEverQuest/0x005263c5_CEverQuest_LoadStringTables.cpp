extern const int g_0x005e8cb8;   // 0x005e8cb8 .rdata 278 (CommandList count; const: the binary holds it in .rdata; shared with InterpretCmd 0x0054572f; defined in CEverQuest_data.cpp)
extern "C" int g_0x00799770; // locale index; C, decided for this address
// 0x005263c5 CEverQuest::LoadStringTables

extern "C" int sprintf(char*, const char*, ...);
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (variadic to prevent cleanup combining) -- own pick-any copy

// StringTable class (the shared header replaces the local class)
#include "StringTable.h"

// Globals

#include "EQMisc.h"   // GameCommand, g_CommandList
extern "C" char strings_Sigh[];   // 0x0060bbc8 a block of strings ("/sigh" ..., CEverQuest_data.cpp), past the table's end

// String constants


#include "CEverQuest.h"
void CEverQuest::LoadStringTables()   // 0x005263c5
{
    char buf[256];
    char found;
    int locale = g_LocaleIndex;

    if (g_pStringTable) {   // 0x007f9490
        delete g_pStringTable;   // 0x007f9490
    }

    g_pStringTable = 0;   // 0x007f9490
    sprintf(buf, "eqstr_%s.txt", g_Locales[locale]);   // 0x00612038

    StringTable* pNew = new StringTable();
    g_pStringTable = pNew;   // 0x007f9490
    pNew->load(buf, 3);

    int i = 0;
    if (i < g_0x005e8cb8) {
        GameCommand* pCmd = g_CommandList;
        do {
            if (pCmd != (GameCommand*)strings_Sigh) {   // Left on purpose: the binary compares each entry's address with 0x0060bbc8, which lies past the table (it ends at 0x0060b0b0), so it is never equal; our code does not show why
                pCmd->localized_name = 0;
            }
            if (pCmd->string_id != -1) {
                char* str = g_pStringTable->getString(pCmd->string_id, (bool*)&found);   // 0x007f9490; 0x00550efe
                if (found == 1) {
                    pCmd->localized_name = str;
                } else {
                    sprintf(buf, "/COMMANDERROR: Could not find /command %s (id %d) in stringtable.  Using english.\n", pCmd->name, pCmd->string_id);   // 0x00611fe4
                    EQTRACE(buf);   // 0x00402314
                }
            }
            i++;
            pCmd++;
        } while (i < g_0x005e8cb8);
    }
}
