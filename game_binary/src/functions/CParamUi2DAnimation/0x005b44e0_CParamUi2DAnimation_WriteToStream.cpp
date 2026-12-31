class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b44e0 CParamUi2DAnimation::WriteToStream (Mac, MMOBUGS EQClasses.h:3619): writes the class to the stream: CParamClass's part
// (0x005b25f0), the three flags, CellWidth, CellHeight, the frame count, then each frame; then GetStreamSize 0x005b4390


#include "ArrayClass2.h"
#include "CParamFrame.h"   // the frames' element (0xE8 bytes; WriteToStream is its vtable slot 3)


#pragma optimize("t", on)
#include "CParamUi2DAnimation.h"
void CParamUi2DAnimation::WriteToStream(CMemoryStream& stream)   // 0x005b44e0
{
    CMemoryStream* s = &stream;
    CParamClass::WriteToStream(*s);   // 0x005b25f0 (the base-class member, called directly on this)

    *s->Cursor = (Cycle != 0);
    s->Cursor = s->Cursor + 1;

    *s->Cursor = (Grid != 0);
    s->Cursor = s->Cursor + 1;

    *s->Cursor = (Vertical != 0);
    s->Cursor = s->Cursor + 1;

    *(int*)(s)->Cursor = CellWidth;
    s->Cursor = s->Cursor + 4;

    *(int*)(s)->Cursor = CellHeight;
    s->Cursor = s->Cursor + 4;

    *(int*)(s)->Cursor = Frames.Count;
    s->Cursor = s->Cursor + 4;

    int i = 0;
    if (Frames.Count > 0) {
        do {
            CParamFrame* item = &Frames.Pages[i >> Frames.PageShift][Frames.PageMask & i];
            item->WriteToStream(*s);   // vtable slot 3
            i++;
        } while (i < Frames.Count);
    }

    CParamUi2DAnimation::GetStreamSize(); // 0x005b4390
}
#pragma optimize("", on)
