// 0x005c15c0 ArrayClass2<CParamListboxColumn>::operator= (ArrayClass2.h's template member): empties this array (Assure 0x005c1720),
// then, unless the source is empty, sizes it to the source's count and copies each column field by field (the strings by
// CXStr::operator= 0x00576140); returns this

#pragma optimize("t", on)

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CParamListboxColumn.h"

// 0x005c15c0
template<> ArrayClass2<CParamListboxColumn>& ArrayClass2<CParamListboxColumn>::operator=(const ArrayClass2<CParamListboxColumn>& other)
{
    ArrayClass2<CParamListboxColumn>* dstSub = this;
    const ArrayClass2<CParamListboxColumn>* srcSub = &other;
    if (dstSub != srcSub) {
        dstSub->Assure(0);   // 0x005c1720
        if (dstSub->Pages != 0)
            dstSub->Count = 0;
        if (srcSub->Count != 0) {
            dstSub->Assure(srcSub->Count);   // 0x005c1720
            if (dstSub->Valid) {
                int i = 0;
                if (srcSub->Count > 0) {
                    do {
                        CParamListboxColumn* src = &srcSub->Pages[i >> srcSub->PageShift][i & srcSub->PageMask];
                        CParamListboxColumn* dst = &dstSub->Pages[i >> dstSub->PageShift][i & dstSub->PageMask];
                        dst->RefCount = src->RefCount;
                        dst->ClassIdx = src->ClassIdx;
                        dst->ItemIdx = src->ItemIdx;
                        dst->Unknown10 = src->Unknown10;
                        dst->ClassName = src->ClassName;     // 0x00576140
                        dst->ItemName = src->ItemName;     // 0x00576140
                        dst->Item = src->Item;   // 0x00576140
                        dst->Header = src->Header;
                        dst->Heading = src->Heading;   // 0x00576140
                        dst->Width = src->Width;
                        dst->Sortable = src->Sortable;
                        dst->DataType = src->DataType;   // 0x00576140
                        i++;
                    } while (i < srcSub->Count);
                }
            }
            dstSub->Count = srcSub->Count;
        }
    }
    return *this;
}

// Link-steering item, NOT recovered source: this file emits ~ArrayClass2<CParamListboxColumn> 0x005c16d0 at eqgame's place
// (dedefine.txt keeps this object's copy). Template members are instantiated at the END of the file, under the optimize state
// there, so the file ends in "t" (eqgame's copy has Reset inline).
#pragma inline_depth(0)
void tu_context_005c15c0_2(ArrayClass2<CParamListboxColumn>* p) { p->ArrayClass2<CParamListboxColumn>::~ArrayClass2(); }
#pragma inline_depth()
