
// 0x005afd30 CParamGaugeDrawTemplate::operator= (MMOBUGS EQClasses.h:3216): copies src's CParamClass fields (the names and Item) and its
// Background, Fill, Lines, LinesFill, EndCapRight, EndCapLeft; returns this
#include "CXStr.h"
#include "CParamGaugeDrawTemplate.h"

#pragma optimize("t", on)
CParamGaugeDrawTemplate& CParamGaugeDrawTemplate::operator=(const CParamGaugeDrawTemplate& src)   // 0x005afd30
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    Background = src.Background;
    Fill = src.Fill;
    Lines = src.Lines;
    LinesFill = src.LinesFill;
    EndCapRight = src.EndCapRight;
    EndCapLeft = src.EndCapLeft;
    return *this;
}
