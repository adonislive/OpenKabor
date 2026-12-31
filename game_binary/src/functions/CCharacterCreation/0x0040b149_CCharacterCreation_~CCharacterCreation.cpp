
// 0x0040b149 CCharacterCreation_~CCharacterCreation

#include "EQ_PC.h"

#include "CSidlScreenWnd.h"

#include "CCharacterCreation.h"
typedef char CCharacterCreation_size_check[sizeof(CCharacterCreation) == 0x3D4 ? 1 : -1];

CCharacterCreation::~CCharacterCreation()   // 0x0040b149
{
    if (NewPC) {
        delete NewPC;
        NewPC = 0;
    }
}
