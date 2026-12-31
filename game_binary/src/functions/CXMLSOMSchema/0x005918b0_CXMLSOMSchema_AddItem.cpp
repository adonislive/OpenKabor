// CXMLSOMSchema::AddItem (0x005918b0)
// Source shape: the pad below comes first in the object, as in CXMLSOMDocumentBase::GetAttrValueInt 0x0058c320's file.

#include "CXMLSOMSchema.h"


extern "C" void g_ctx_pad_CXMLSOMSchema_AddItem(void) { }   // 0x005918b0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)
bool CXMLSOMSchema::AddItem(CXStr itemType, CXStr itemValue)   // 0x005918b0
{
    for (int i = 0; i < ElementTypes.Count; i++) {
        if (ElementTypes.Pages[i >> ElementTypes.PageShift][ElementTypes.PageMask & i].Name.operator==(itemType)) { // 0x00576a70
            ArrayClass2<CXStr>* sa = &ElementTypes.Pages[i >> ElementTypes.PageShift][ElementTypes.PageMask & i].Items;
            int n = sa->Count;
            if (n >= 0) {
                sa->Assure(n + 1);   // 0x00578880
                if (sa->Valid)
                    sa->Count = n + 1;
                if (sa->Valid)
                    sa->Pages[n >> sa->PageShift][sa->PageMask & n].operator=(itemValue); // 0x00576140
            }
            return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)
