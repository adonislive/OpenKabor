
// 0x0050230c GetCommandString
// PPC GetCommandString__FPC5EQCmd (in this function's slot, between GetKeypressDescription 0x00501eaa and ConvertItemTags
// 0x00502322; PPC's do_help calls it); Mac has no such name. Ours was getCommandDescription, which misleads: it returns
// the command's text (its localized name, else its name), not a description.
#include "EQMisc.h"   // GameCommand

extern "C" char* __cdecl GetCommandString(const GameCommand* entry)   // 0x0050230c
{
    if (entry) {
        char* desc = entry->localized_name;
        if (!desc)
            desc = entry->name;
        return desc;
    }
    return 0;
}
