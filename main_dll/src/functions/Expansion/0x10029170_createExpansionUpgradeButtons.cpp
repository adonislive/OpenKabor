#include "Expansion.h"

// 0x10029170 -- makes the buttons for the expansions that the account doesn't have, and for the Trilogy. Returns 1 when it made some.
// Mistake of the DLL: count should be how many are missing, but 0x10029350 passes how many the account has; so there are buttons only when it has all
// three; no harm, because nothing leads to that screen in this version
short __cdecl createExpansionUpgradeButtons(UIButton **kunark, UIButton **velious, UIButton **luclin, UIButton **trilogy,
    UIButton **unused1, UIButton **unused2, int count)
{
    int flags = getExpansionFlags(accountExpansions);   // 0x101e6e20
    switch (count) {
    case 0:
        return 0;
    case 1:
        switch (flags) {
        case EXPANSION_KUNARK | EXPANSION_VELIOUS:
            createTwoExpansionButtons(luclin, trilogy, L"upgrade_luclin.bmp", L"upgrade_luclin_up.bmp", L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        case EXPANSION_KUNARK | EXPANSION_LUCLIN:
            createTwoExpansionButtons(velious, trilogy, L"upgrade_velious.bmp", L"upgrade_velious_up.bmp", L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        case EXPANSION_VELIOUS | EXPANSION_LUCLIN:
            createTwoExpansionButtons(kunark, trilogy, L"upgrade_kunark.bmp", L"upgrade_kunark_up.bmp", L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        }
        break;
    case 2:
        switch (flags) {
        case EXPANSION_KUNARK:
            createThreeExpansionButtons(luclin, velious, trilogy, L"upgrade_luclin.bmp", L"upgrade_luclin_up.bmp", L"upgrade_velious.bmp",
                L"upgrade_velious_up.bmp",
                L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        case EXPANSION_VELIOUS:
            createThreeExpansionButtons(luclin, kunark, trilogy, L"upgrade_luclin.bmp", L"upgrade_luclin_up.bmp", L"upgrade_kunark.bmp",
                L"upgrade_kunark_up.bmp",
                L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        case EXPANSION_LUCLIN:
            createThreeExpansionButtons(kunark, velious, trilogy, L"upgrade_kunark.bmp", L"upgrade_kunark_up.bmp", L"upgrade_velious.bmp",
                L"upgrade_velious_up.bmp",
                L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
            return 1;
        }
        break;
    case 3:
        createFourExpansionButtons(luclin, kunark, velious, trilogy, L"upgrade_luclin.bmp", L"upgrade_luclin_up.bmp", L"upgrade_kunark.bmp",
            L"upgrade_kunark_up.bmp",
            L"upgrade_velious.bmp", L"upgrade_velious_up.bmp", L"upgrade_trilogy.bmp", L"upgrade_trilogy_up.bmp");
        return 1;
    }
    return 0;
}
