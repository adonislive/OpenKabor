#include "CPetitionQWnd.h"
#include "EQMisc.h"

// 0x0042e727 CPetitionQWnd_GetCurrentPetitionersName
char* CPetitionQWnd::GetCurrentPetitionersName()   // 0x0042e727
{
    char* result = 0;
    if (Petition.id_num != -1)
        result = Petition.char_name;
    return result;
}
