// CSidlManager::FindScreenPieceTemplate(CXStr) (0x0059b410) -- the screen piece template by name
// (MMOBUGS EQClasses.h:3968 and Mac: FindScreenPieceTemplate(CXStr) const)
#include "CSidlManager.h"
#pragma optimize("t", on)

CScreenPieceTemplate* CSidlManager::FindScreenPieceTemplate(CXStr name) const   // 0x0059b410
{
    return (CScreenPieceTemplate*)FindObject((const ArrayClass<void*>*)&ScreenPieceTemplates, ScreenPieceTemplateNames, name);   // 0x0059b520
}
