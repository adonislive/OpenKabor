#include <string.h>  // strcpy (the real C runtime header)
#include "CCharacterCreation.h"
#include "CButtonWnd.h"
// 0x0040c4e3 CCharacterCreation::SelectStartingCity(int cityId) - 315B
// FIX from t5: use canonical CXStr pattern from CCompassWnd ctor.
// Struct with declared ctor, copy ctor, destructor (none defined).
// Pass CXStr((const char*)cityDescription) as temp arg.

#include "CXStr.h"

#include "CStmlWnd.h"


#include "StringTable.h"




// 0x0040c4e3 CCharacterCreation_SelectStartingCity
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1072, void SelectStartingCity(int)); ours: StartingCity. It
// unchecks the previous city's button, keeps the new city in PreviousCityId and shows its description in CityText.
// Callers: WndNotification 0x0040b46f, InitStartingCities 0x0040bd23 (first with -1).
void CCharacterCreation::SelectStartingCity(int cityId)   // 0x0040c4e3
{
    int zero = 0;
    char cityDescription[512];

    int prev = PreviousCityId;
    if (prev >= zero && prev < 14) {
        void* btn = (void*)CityButton[prev];
        if (btn != (void*)zero) {
            ((CButtonWnd*)btn)->SetCheck(zero); // 0x00595790
        }
    }
    PreviousCityId = cityId;

    char* str;
    switch ((unsigned int)cityId) {
        case 0:  str = g_pStringTable->getString(STR_ERUDIN_CITY_OF_THE_ERUDITES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 1:  str = g_pStringTable->getString(STR_QEYNOS_CITY_OF_MEN, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 2:  str = g_pStringTable->getString(STR_HALAS_CITY_OF_THE_BARBARIANS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 3:  str = g_pStringTable->getString(STR_RIVERVALE_CITY_OF_THE_HALFLINGS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 4:  str = g_pStringTable->getString(STR_FREEPORT_CITY_OF_MEN, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 5:  str = g_pStringTable->getString(STR_NERIAK_CITY_OF_THE_DARK_ELVES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 6:  str = g_pStringTable->getString(STR_GROBB_CITY_OF_THE_TROLLS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 7:  str = g_pStringTable->getString(STR_OGGOK_CITY_OF_THE_OGRES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 8:  str = g_pStringTable->getString(STR_KALADIM_CITY_OF_THE_DWARVES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 9:  str = g_pStringTable->getString(STR_KELETHIN_CITY_OF_THE_ELVES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 10: str = g_pStringTable->getString(STR_FELWITHE_CITY_OF_THE_HIGH_ELVES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 11: str = g_pStringTable->getString(STR_AKANON_CITY_OF_THE_GNOMES, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 12: str = g_pStringTable->getString(STR_CABILIS_CITY_OF_THE_IKSAR, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        case 13: str = g_pStringTable->getString(STR_SHAR_VAHL_CITY_OF_THE_VAH, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
        default:
            cityDescription[0] = (char)zero;
            goto label_done;
    }
    strcpy(cityDescription, str);  // 0x005c63c0

label_done:
    if (CityText != (CStmlWnd*)zero) {
        CityText->SetSTMLTextWithoutHistory(CXStr((const char*)cityDescription)); // 0x00589010
    }
}
