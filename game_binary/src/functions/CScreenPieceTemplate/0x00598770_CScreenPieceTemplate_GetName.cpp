// CScreenPieceTemplate::GetName (0x00598770) -- a copy of the name (+0x20)
// (MMOBUGS EQClasses.h:3919 GetName() const)
#pragma optimize("t", on)
#include "CScreenPieceTemplate.h"

CXStr CScreenPieceTemplate::GetName() const   // 0x00598770
{
    return Item;
}
