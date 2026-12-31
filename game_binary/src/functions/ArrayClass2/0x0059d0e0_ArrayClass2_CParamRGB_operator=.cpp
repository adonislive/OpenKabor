// 0x0059d0e0 ArrayClass2<CParamRGB>::operator= (Mac, PPC; our earlier name: ItemContainer_copyUIElementArray): Assure(0) 0x0059d3e0;
// for a non-empty source, Assure(its count) 0x0059d3e0, each element copied field by field, then the count; returns itself.
// Source shape: named locals dstSub / srcSub and nested ifs, the count stored inside the non-empty block.
#pragma optimize("t", on)

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CParamRGB.h"   // the 0x30-byte element

template<> ArrayClass2<CParamRGB>& ArrayClass2<CParamRGB>::operator=(const ArrayClass2<CParamRGB>& srcParam)   // 0x0059d0e0
{
    ArrayClass2<CParamRGB>* dstSub = this;
    const ArrayClass2<CParamRGB>* srcSub = &srcParam;
    if (dstSub != srcSub) {
        dstSub->Assure(0); // 0x0059d3e0
        if (dstSub->Pages != 0)
            dstSub->Count = 0;
        if (srcSub->Count != 0) {
            dstSub->Assure(srcSub->Count); // 0x0059d3e0
            if (dstSub->Valid) {
                int i = 0;
                if (srcSub->Count > 0) {
                    do {
                        CParamRGB* srcElem = &srcSub->Pages[i >> srcSub->PageShift][i & srcSub->PageMask];
                        CParamRGB* dstElem = &dstSub->Pages[i >> dstSub->PageShift][i & dstSub->PageMask];
                        dstElem->RefCount  = srcElem->RefCount;    // the element's fields, copied one by one here
                        dstElem->ClassIdx  = srcElem->ClassIdx;
                        dstElem->ItemIdx   = srcElem->ItemIdx;
                        dstElem->Unknown10 = srcElem->Unknown10;
                        dstElem->ClassName = srcElem->ClassName;   // CXStr::operator=(const CXStr&) 0x00576140
                        dstElem->ItemName  = srcElem->ItemName;    // CXStr::operator=(const CXStr&) 0x00576140
                        dstElem->Item      = srcElem->Item;        // CXStr::operator=(const CXStr&) 0x00576140
                        dstElem->Alpha = srcElem->Alpha;
                        dstElem->R     = srcElem->R;
                        dstElem->G     = srcElem->G;
                        dstElem->B     = srcElem->B;
                        i++;
                    } while (i < srcSub->Count);
                }
            }
            dstSub->Count = srcSub->Count;
        }
    }
    return *this;
}
// Link-steering items, NOT recovered source: eqgame has ??1CXMLEnumInfo 0x0059d1e0 and ??1CXMLDataClass
// 0x0059d280 right after this function; these helpers make this object emit both (in that order), as 0x00596c10 does
#include "CXMLParamManager.h"
inline CXMLEnumInfo::~CXMLEnumInfo()   // 0x0059d1e0
{
}
inline CXMLDataClass::~CXMLDataClass()   // 0x0059d280
{
}
#pragma inline_depth(0)
void tu_context_0059d0e0_1(CXMLEnumInfo* p) { p->CXMLEnumInfo::~CXMLEnumInfo(); }   // Link-steering item, NOT recovered source
void tu_context_0059d0e0_2(CXMLDataClass* p) { p->CXMLDataClass::~CXMLDataClass(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
