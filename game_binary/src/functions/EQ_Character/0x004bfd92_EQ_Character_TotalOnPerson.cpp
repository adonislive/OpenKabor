// 0x004bfd92 EQ_Character_TotalOnPerson
#include "EQ_Character.h"
// It returns long, as MMOBUGS declares it (ours returned int).
long EQ_Character::TotalOnPerson()
{
    return ((Platinum * 10 + Gold) * 10 + Silver) * 10 + Copper;
}
