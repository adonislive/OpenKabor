// CSidlManager::GetScreenPieceEnum (0x0059b220) -- which of the four static screen piece classes the template is (-1: none)
// (Mac: GetScreenPieceEnum(CScreenPieceTemplate*) const; MMOBUGS EQClasses.h:3985 returns enum EStaticScreenPieceClasses, kept as
// int)

#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CScreenPieceTemplate.h"
int CSidlManager::GetScreenPieceEnum(CScreenPieceTemplate* tmpl) const   // 0x0059b220
{
    int pieceId;
    if (tmpl->RuntimeTypes.Count > 0) {   // the last class id the template's constructors added
        unsigned int last = tmpl->RuntimeTypes.Count - 1;
        int bucket = (int)last >> tmpl->RuntimeTypes.PageShift;
        int index = (unsigned int)tmpl->RuntimeTypes.PageMask & last;
        pieceId = tmpl->RuntimeTypes.Pages[bucket][index];
    } else {
        pieceId = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ScreenPieceClassIds[i] == pieceId)
            return i;
    }
    return -1;
}
