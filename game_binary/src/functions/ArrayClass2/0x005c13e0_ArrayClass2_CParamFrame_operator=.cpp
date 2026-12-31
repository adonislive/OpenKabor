#include "CParamRGB.h"
#include "CXMLData.h"
#include "CParamFrame.h"   // the frame element
// 0x005c13e0 ArrayClass2<CParamFrame>::operator= (Mac): copies src's frames into this array: cleared and sized
// (ArrayClass2<CParamFrame>::Assure 0x0059d560), then each frame member by member: the CXMLData parts (CXMLData::operator= 0x005985b0),
// Item and Texture (CXStr::operator= 0x00576140), Location, Size, Hotspot, Duration, Shading (written out: ArrayClass2<CParamRGB>'s
// CXMLSOMNode_resizeHashTable 0x0059d350, Assure 0x0059d3e0, GetElementRefIdx 0x0059d320, CParamRGB::operator= 0x00598540), Specular
// (ArrayClass2<CParamRGB>::operator= 0x0059d0e0) and SavedCursors (ArrayClass2<CXMLSOMCursor>::operator= 0x00592040); the count last
#pragma optimize("t", on)

#include "CXStr.h"
#include "ArrayClass2.h"   // the frame array and operator= <CXMLSOMCursor> 0x00592040
template<> ArrayClass2<CParamFrame>& ArrayClass2<CParamFrame>::operator=(const ArrayClass2<CParamFrame>& src)   // 0x005c13e0
{
    const ArrayClass2<CParamFrame>* srcSub = &src;
    if (this != srcSub) {
        ArrayClass2<CParamFrame>* dstSub = this;
        dstSub->Assure(0); // 0x0059d560
        if (dstSub->Pages != 0)
            dstSub->Count = 0;
        if (srcSub->Count != 0) {
            dstSub->Assure(srcSub->Count); // 0x0059d560
            if (dstSub->Valid != 0) {
                int i = 0;
                if (srcSub->Count > 0) {
                    do {
                        int so = srcSub->PageMask & i;
                        CParamFrame* srcItem = &srcSub->Pages[i >> srcSub->PageShift][so];
                        int doff = dstSub->PageMask & i;
                        CParamFrame* dstItem = &dstSub->Pages[i >> dstSub->PageShift][doff];

                        dstItem->CXMLData::operator=(*srcItem); // 0x005985b0
                        dstItem->Item = srcItem->Item; // 0x00576140
                        dstItem->Texture = srcItem->Texture; // 0x00576140
                        CParamPoint* sa = &srcItem->Location;
                        CParamPoint* da = &dstItem->Location;
                        da->CXMLData::operator=(*sa); // 0x005985b0
                        da->X = sa->X;
                        da->Y = sa->Y;
                        CParamSize* ss = &srcItem->Size;
                        CParamSize* ds = &dstItem->Size;
                        ds->CXMLData::operator=(*ss); // 0x005985b0
                        ds->CX = ss->CX;
                        ds->CY = ss->CY;
                        sa = &srcItem->Hotspot;
                        da = &dstItem->Hotspot;
                        da->CXMLData::operator=(*sa); // 0x005985b0
                        da->X = sa->X;
                        da->Y = sa->Y;
                        dstItem->Duration = srcItem->Duration;

                        ArrayClass2<CParamRGB>* sic = &srcItem->Shading;
                        ArrayClass2<CParamRGB>* dic = &dstItem->Shading;
                        if (dic != sic) {
                            dic->CXMLSOMNode_resizeHashTable(0);   // 0x0059d350
                            if (sic->Count != 0) {
                                dic->Assure(sic->Count); // 0x0059d3e0
                                if (dic->Valid != 0) {
                                    int j = 0;
                                    if (sic->Count > 0) {
                                        do {
                                            dic->GetElementRefIdx(j) = sic->GetElementRefIdx(j);   // CParamRGB::operator= 0x00598540, GetElementRefIdx 0x0059d320
                                            j++;
                                        } while (j < sic->Count);
                                    }
                                }
                                dic->Count = sic->Count;
                            }
                        }

                        dstItem->Specular = srcItem->Specular;   // ArrayClass2<CParamRGB>::operator= 0x0059d0e0
                        dstItem->SavedCursors = srcItem->SavedCursors;   // 0x00592040

                        i++;
                    } while (i < src.Count);
                }
            }
            dstSub->Count = srcSub->Count;
        }
    }
    return *this;
}
