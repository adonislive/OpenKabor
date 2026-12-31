// 0x0057df20 CStaticScreenPieceTemplate::CStaticScreenPieceTemplate(CParamStaticScreenPiece*) - SEH constructor, returns this.
// Source shape: a pad function before the ctor (below), so the ctor is not the first function in its object: as the first, VC6
// writes its SEH epilogue twice (19 bytes more) where the original shares it. The array is reached through a pointer
// (a = &RuntimeTypes).
#pragma optimize("t", on)


#include "CStaticScreenPieceTemplate.h"
#include "CParamStaticScreenPiece.h"   // the parameter's class

// Pad before the ctor, so its SEH epilogue is shared (jmp), not written twice. Unreferenced; /OPT:REF drops it.
extern "C" void g_ctx_pad_CStaticScreenPieceTemplate_CStaticScreenPieceTemplate(void) { }   // 0x0057df20; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

CStaticScreenPieceTemplate::CStaticScreenPieceTemplate(CParamStaticScreenPiece* xmlData) : CScreenPieceTemplate(xmlData)  // 0x0057df20
{
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the type id 0xF
    unsigned int count = a->Count;
    int requiredArraySize;
    if ((int)count >= 0) {
        requiredArraySize = (int)count + 1;
        if ((a->Valid != 0) && (0 < requiredArraySize)) {
            int pageCount;
            requiredArraySize = ((requiredArraySize - 1) >> a->PageShift) + 1;
            if (requiredArraySize > a->PageCount) {
                void* newArray = operator new(requiredArraySize * 4); // op_new
                if (newArray == 0) {
                    a->Valid = 0;
                }
                else {
                    int arrayIndex = 0;
                    if (0 < a->PageCount) {
                        do {
                            arrayIndex = arrayIndex + 1;
                            ((int**)newArray)[arrayIndex - 1] = a->Pages[arrayIndex - 1];
                        } while (arrayIndex < a->PageCount);
                    }
                    pageCount = a->PageCount;
                    if (pageCount < requiredArraySize) {
                        void** arrayPtr = (void**)((int)newArray + pageCount * 4);
                        while (pageCount < requiredArraySize) {
                            void* newSubArray = operator new(a->PageSize << 2); // op_new
                            *arrayPtr = newSubArray;
                            if (newSubArray == 0) {
                                a->Valid = 0;
                                break;
                            }
                            pageCount = pageCount + 1;
                            arrayPtr = arrayPtr + 1;
                        }
                    }
                    if (a->Valid != 0) {
                        operator delete(a->Pages); // op_delete
                        a->Pages = (int**)newArray;
                        a->PageCount = requiredArraySize;
                    }
                }
            }
            if (a->Valid == 0) {
                pageCount = 0;
                if (0 < a->PageCount) {
                    do {
                        operator delete(a->Pages[pageCount]); // op_delete
                        pageCount = pageCount + 1;
                    } while (pageCount < a->PageCount);
                }
                operator delete(a->Pages); // op_delete
                a->Pages = 0;
                a->PageCount = 0;
                a->Count = 0;
            }
        }
        if (a->Valid != 0) {
            a->Count = count + 1;
        }
        if (a->Valid != 0) {
            a->Pages[(int)count >> a->PageShift][a->PageMask & count] = 0xf;
        }
    }
    if (xmlData == 0) AutoDraw = 1;
    else AutoDraw = xmlData->AutoDraw;
}
#pragma optimize("", on)
