#include "ServerList.h"
#include "TextStyles.h"

// 0x100274c0 -- the color for an account's expansions. Case 1 never happens: 0x100274b0 takes that bit away
int __cdecl getExpansionColor(int flags)
{
    switch (getExpansionFlags(flags)) {
    case 1:
        return TEXTCOLOR_BLACK;
    case EXPANSION_KUNARK:
        return TEXTCOLOR_RED;
    case EXPANSION_VELIOUS:
        return TEXTCOLOR_BLUE;
    case EXPANSION_LUCLIN:
        return 0xc26791;   // violet
    case EXPANSION_KUNARK | EXPANSION_VELIOUS:
    case EXPANSION_KUNARK | EXPANSION_LUCLIN:
    case EXPANSION_VELIOUS | EXPANSION_LUCLIN:
        return TEXTCOLOR_YELLOW;
    case EXPANSION_KUNARK | EXPANSION_VELIOUS | EXPANSION_LUCLIN:
        return TEXTCOLOR_WHITE;
    }
    return TEXTCOLOR_WHITE;
}
