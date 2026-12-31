// COMPILE_FLAGS: /Og /Oy
// 0x005afda0 CParamSpellGemDrawTemplate::operator= (MMOBUGS EQClasses.h:3454): copies src's CParamClass fields (the names and Item) and its
// Holder, Background, Highlight; returns this
// Left on purpose (measured): without the COMPILE_FLAGS line (so compiled /O1) it compiles to other code of
// the same size
#include "CXStr.h"
#include "CParamSpellGemDrawTemplate.h"

CParamSpellGemDrawTemplate& CParamSpellGemDrawTemplate::operator=(const CParamSpellGemDrawTemplate& source)   // 0x005afda0
{
    RefCount = source.RefCount;
    ClassIdx = source.ClassIdx;
    ItemIdx = source.ItemIdx;
    Unknown10 = source.Unknown10;
    ClassName = source.ClassName; // 0x00576140
    ItemName = source.ItemName; // 0x00576140
    Item = source.Item; // 0x00576140
    Holder = source.Holder;
    Background = source.Background;
    Highlight = source.Highlight;
    return *this;
}
