// CSidlManager::FindScreenPieceTemplate(unsigned int) (0x0059b3f0) -- the screen piece template by XML id
// (MMOBUGS EQClasses.h:3969 and Mac: FindScreenPieceTemplate(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CScreenPieceTemplate* CSidlManager::FindScreenPieceTemplate(unsigned int id) const   // 0x0059b3f0
{
    return (CScreenPieceTemplate*)FindObject((const ArrayClass<void*>*)&ScreenPieceTemplates, ScreenPieceTemplateNames, id);   // 0x0059b4a0
}
