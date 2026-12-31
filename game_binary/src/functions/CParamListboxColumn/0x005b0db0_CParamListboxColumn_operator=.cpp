
// 0x005b0db0 CParamListboxColumn::operator= (Mac, MMOBUGS EQClasses.h:3280): copies src's CXMLData fields, Item, Header, Heading, Width,
// Sortable and DataType; returns this
#include "CXStr.h"
#include "CParamListboxColumn.h"

#pragma optimize("t", on)
CParamListboxColumn& CParamListboxColumn::operator=(const CParamListboxColumn& src)   // 0x005b0db0
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    Header = src.Header;
    Heading = src.Heading; // 0x00576140
    Width = src.Width;
    Sortable = src.Sortable;
    DataType = src.DataType; // 0x00576140
    return *this;
}
