#include "ServerList.h"

// 0x10027540 -- the text for an account's expansions, 0 for none. Case 1 never happens: 0x100274b0 takes that bit away. Mistake of the DLL: The
// Planes of Power has no case, so an account that has it gets 0 too, whatever else it has
const wchar_t * __cdecl getExpansionText(int flags)
{
    switch (getExpansionFlags(flags)) {
    case 1:
        return 0;
    case EXPANSION_KUNARK:
        return eqText.strings[KUNARK_ENABLED];   // 0x1007ff60
    case EXPANSION_VELIOUS:
        return eqText.strings[VELIOUS_ENABLED];   // 0x1007ff60
    case EXPANSION_LUCLIN:
        return eqText.strings[LUCLIN_ENABLED];   // 0x1007ff60
    case EXPANSION_KUNARK | EXPANSION_VELIOUS:
    case EXPANSION_KUNARK | EXPANSION_LUCLIN:
    case EXPANSION_VELIOUS | EXPANSION_LUCLIN:
    case EXPANSION_KUNARK | EXPANSION_VELIOUS | EXPANSION_LUCLIN:
        return eqText.strings[EXPANSIONS_ENABLED];   // 0x1007ff60
    }
    return 0;
}
