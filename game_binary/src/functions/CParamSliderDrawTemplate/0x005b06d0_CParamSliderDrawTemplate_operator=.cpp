// 0x005b06d0 CParamSliderDrawTemplate::operator= (MMOBUGS EQClasses.h:3422): copies src's CParamClass fields (the names and Item), its Thumb
// (field by field), Background, EndCapRight, EndCapLeft and SavedCursors (resized, then each cursor's node assigned, 0x0058b990);
// returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamSliderDrawTemplate.h"

#pragma optimize("t", on)
CParamSliderDrawTemplate& CParamSliderDrawTemplate::operator=(const CParamSliderDrawTemplate& src)   // 0x005b06d0
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    Thumb.RefCount = src.Thumb.RefCount;
    Thumb.ClassIdx = src.Thumb.ClassIdx;
    Thumb.ItemIdx = src.Thumb.ItemIdx;
    Thumb.Unknown10 = src.Thumb.Unknown10;
    Thumb.ClassName = src.Thumb.ClassName; // 0x00576140
    Thumb.ItemName = src.Thumb.ItemName; // 0x00576140
    Thumb.Item = src.Thumb.Item; // 0x00576140
    Thumb.Normal = src.Thumb.Normal;
    Thumb.Pressed = src.Thumb.Pressed;
    Thumb.Flyby = src.Thumb.Flyby;
    Thumb.Disabled = src.Thumb.Disabled;
    Thumb.PressedFlyby = src.Thumb.PressedFlyby;
    Thumb.NormalDecal = src.Thumb.NormalDecal;
    Thumb.PressedDecal = src.Thumb.PressedDecal;
    Thumb.FlybyDecal = src.Thumb.FlybyDecal;
    Thumb.DisabledDecal = src.Thumb.DisabledDecal;
    Thumb.PressedFlybyDecal = src.Thumb.PressedFlybyDecal;
    Background = src.Background;
    EndCapRight = src.EndCapRight;
    EndCapLeft = src.EndCapLeft;

    const ArrayClass2<CXMLSOMCursor>* srcH = &src.SavedCursors;
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->Assure(0);   // 0x00592130
        if (dstH->Pages) {
            dstH->Count = 0;
        }
        if (srcH->Count != 0) {
            dstH->Assure(srcH->Count);   // 0x00592130
            if (dstH->Valid) {
                for (int i = 0; i < srcH->Count; ++i) {
                    int s_off = i & srcH->PageMask;
                    int s_row = i >> srcH->PageShift;
                    CXMLSOMCursor* src_e = srcH->Pages[s_row] + s_off;
                    int d_off = i & dstH->PageMask;
                    int d_row = i >> dstH->PageShift;
                    CXMLSOMCursor* dst_e = dstH->Pages[d_row] + d_off;
                    dst_e->Node = src_e->Node;   // 0x0058b990
                    dst_e->ChildIdx = src_e->ChildIdx;
                }
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)
