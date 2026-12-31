#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CXMLSOMSchema::FindItem (0x00591730)
#pragma optimize("t", on)
extern "C" void g_ctx_pad_CXMLSOMSchema_FindItem(void) { }   // 0x00591730; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#include "CXMLSOMSchema.h"


bool CXMLSOMSchema::FindItem(CXStr itemType, CXStr itemValue)   // 0x00591730
{
    CXMLSOMSchema* const self_ = this;
    for (int i = 0; i < self_->ElementTypes.Count; i++) {
        if (self_->ElementTypes.Pages[i >> self_->ElementTypes.PageShift][self_->ElementTypes.PageMask & i].Name.operator==(itemType)) { // 0x00576a70
            ArrayClass2<CXStr>* sa = &self_->ElementTypes.Pages[i >> self_->ElementTypes.PageShift][self_->ElementTypes.PageMask & i].Items;


            for (int j = 0; j < sa->Count; j++) {
                int jj = j;


                if (sa->Pages[j >> sa->PageShift][sa->PageMask & jj].operator==(itemValue)) { // 0x00576a70
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
#pragma optimize("", on)
