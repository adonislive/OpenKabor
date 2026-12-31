#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x0059d770 ArrayClass<CXStr>::Assure (our earlier name: DynamicArray_resizeDynamicStringArray)


#pragma optimize("t", on)

extern "C" int g_ctx_pad_ArrayClass_CXStr_Assure(int a, int b) { return a * b + 1; }   // 0x0059d770; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)


// element class for the 0x30-byte vector deleting dtor (??_E, dtor 0x597c00)

// element class for the 0xe8-byte vector deleting dtor (??_E, dtor 0x597910)

#include "ArrayClass.h"

template<> void ArrayClass<CXStr>::Assure(int newSize)   // 0x0059d770
{
    if (newSize == 0)
        return;
    if (newSize <= alloc && data != 0)
        return;

    int newCapacity = newSize * 2 + 8;
    CXStr* newArray = new CXStr[newCapacity];

    if (newArray != 0) {
        if (data != 0) {
            int i = 0;
            if (count > 0) {
                do {
                    newArray[i] = data[i];   // CXStr::operator=(const CXStr&) 0x00576140
                    i++;
                } while (i < count);
            }
        }
        if (data != 0)
            delete[] data;
        data = newArray;
        alloc = newCapacity;
        return;
    }

    if (data != 0)
        delete[] data;
    data = 0;
    alloc = 0;
    flag = 0;
}

// Link-steering items, NOT recovered source: eqgame's run after
// this main holds ??_ECParamRGB and ??_ECParamFrame. The helpers are never called (/OPT:REF drops them); their delete[] makes this
// object emit the two vector deleting dtors here, in the "t" state, as 0x0059d3e0 / 0x0059d560 do.
#include "CParamRGB.h"
#include "CParamFrame.h"
#pragma inline_depth(0)
CParamRGB* tu_context_0059d770_2(int n) { return new CParamRGB[n]; }       // Link-steering item, NOT recovered source
void tu_context_0059d770_3(CParamRGB* p) { delete[] p; }                   // Link-steering item, NOT recovered source
CParamFrame* tu_context_0059d770_4(int n) { return new CParamFrame[n]; }   // Link-steering item, NOT recovered source
void tu_context_0059d770_5(CParamFrame* p) { delete[] p; }                 // Link-steering item, NOT recovered source
#pragma inline_depth()

// was here: use_dtors (forced the ??_E of the 0x30 / 0xe8 element classes g_0x00597c00 / g_0x00597910 -- now produced by 0x0059d3e0 /
// 0x0059d560, compiler_generated.txt) and the trailing DynHashTbl::cleanupPages (0x10-byte elements g_0x0059d9c0); both after the target,
// so not part of its compile; they spelled ??0/??1 g_0x00597c00 / g_0x00597910 and ??1g_0x0059d9c0, which no file defines (not-in-audit unit).
// Link-steering items, NOT recovered source: an identical-code twin of ??1ArrayClass2<CKeyCXStrElementType> (0x0059d950) under a name
// of its own, after this file's main, so the identical-code fold can keep that copy here (a coin, judged in the re-tune); kept
// alive by link.py's twin keep-alive list; the pointer only makes this object emit the twin (/OPT:REF drops it)
#include "CXMLDataManager.h"
struct tu_context_0059d770_1 : ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType> { void key() { Reset(); } };
__declspec(selectany) void (tu_context_0059d770_1::*tu_context_0059d770_1_ref)() = &tu_context_0059d770_1::key;
#pragma optimize("", on)
