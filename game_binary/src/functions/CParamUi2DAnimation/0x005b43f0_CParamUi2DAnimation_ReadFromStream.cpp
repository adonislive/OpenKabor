class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamClass.h"
// 0x005b43f0 CParamUi2DAnimation::ReadFromStream (Mac, MMOBUGS EQClasses.h:3618): reads the class from the stream: CParamClass's part
// (0x005b25c0), the three flags, CellWidth, CellHeight, the frame count (Frames sized to it), then each frame; then GetStreamSize 0x005b4390
// Source shape: in the frame loop the page shift is read into its own local (sh); the mask is read in place


#pragma optimize("t", on)
#include "ArrayClass2.h"   // the frame array




#include "CParamUi2DAnimation.h"   // the real class


void CParamUi2DAnimation::ReadFromStream(CMemoryStream& stream)   // 0x005b43f0
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member, called directly)

    Cycle = *ds->Cursor++ ? true : false;
    Grid = *ds->Cursor++ ? true : false;
    Vertical = *ds->Cursor++ ? true : false;

    CellWidth = *(int*)(ds)->Cursor;
    ds->Cursor += 4;

    CellHeight = *(int*)(ds)->Cursor;
    ds->Cursor += 4;

    int saved_count = *(int*)(ds)->Cursor;
    ds->Cursor += 4;

    ArrayClass2<CParamFrame>* arrp = &Frames;
    arrp->Assure(saved_count); // 0x0059d560

    if (arrp->Pages != 0) {
        arrp->Count = saved_count;
    }

    saved_count = *(volatile int*)&Frames.Count;
    int i = 0;
    if (saved_count > 0) {
        do {
            int sh = arrp->PageShift;
            (&arrp->Pages[i >> sh][i & arrp->PageMask])->ReadFromStream(*ds);
            i++;
        } while (i < Frames.Count);
    }

    CParamUi2DAnimation::GetStreamSize(); // 0x005b4390
}
#pragma optimize("", on)
