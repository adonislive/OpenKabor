// CXMLDataManager::Set (0x005aaa20) -- copies the other's classes (each class's items with their references), then
// IndexAll (slot 10, 0x005aac00)
// (Mac, MMOBUGS EQClasses.h:4792 virtual void Set(CXMLDataManager&); vtable slot 9); the original inlines both arrays' assignments (Mac
// ArrayClass2<CXMLDataClass>::operator=, ArrayClass2<CXMLDataPtr>::operator=), written out here on Classes (+0x58) and Items (+0x10)
#pragma optimize("t", on)
#include "CXMLDataManager.h"
void CXMLDataManager::Set(CXMLDataManager& other)   // 0x005aaa20
{
    ArrayClass2<CXMLDataClass>* dstSub = &Classes;
    ArrayClass2<CXMLDataClass>* srcSub = &other.Classes;
    if (dstSub != srcSub) {
        dstSub->Assure(0);
        if (dstSub->Pages != 0)
            dstSub->Count = 0;
        if (srcSub->Count != 0) {
            dstSub->Assure(srcSub->Count);
            if (dstSub->Valid) {
                int i = 0;
                if (srcSub->Count > 0) {
                    do {
                        CXMLDataClass* srcEntry = &srcSub->Pages[i >> srcSub->PageShift][i & srcSub->PageMask];
                        CXMLDataClass* dstEntry = &dstSub->Pages[i >> dstSub->PageShift][i & dstSub->PageMask];
                        dstEntry->Name = srcEntry->Name;   // CXStr::operator=(const CXStr&) 0x00576140
                        dstEntry->SuperType = srcEntry->SuperType;   // CXStr::operator=(const CXStr&) 0x00576140
                        dstEntry->ClassIdx = srcEntry->ClassIdx;
                        dstEntry->SuperIdx = srcEntry->SuperIdx;
                        ArrayClass2<CXMLDataPtr>* dstNC = &dstEntry->Items;
                        ArrayClass2<CXMLDataPtr>* srcNC = &srcEntry->Items;
                        if (dstNC != srcNC) {
                            dstNC->Assure(0); // 0x005aac10
                            if (dstNC->Pages != 0)
                                dstNC->Count = 0;
                            if (srcNC->Count != 0) {
                                dstNC->Assure(srcNC->Count); // 0x005aac10
                                if (dstNC->Valid) {
                                    int j = 0;
                                    if (srcNC->Count > 0) {
                                        do {
                                            CXMLDataPtr* srcNE = &srcNC->Pages[j >> srcNC->PageShift][j & srcNC->PageMask];
                                            CXMLDataPtr* dstNE = &dstNC->Pages[j >> dstNC->PageShift][j & dstNC->PageMask];
                                            if (dstNE != srcNE) {
                                                CXMLData* obj = dstNE->Data;
                                                if (obj) {
                                                    obj->RefCount--;
                                                    CXMLData* obj2 = dstNE->Data;
                                                    if (obj2->RefCount == 0) {
                                                        delete obj2;
                                                        dstNE->Data = 0;
                                                    }
                                                }
                                                dstNE->IsLeaf = srcNE->IsLeaf;
                                                CXMLData* newRef = srcNE->Data;
                                                dstNE->Data = newRef;
                                                if (newRef)
                                                    newRef->RefCount++;
                                            }
                                            j++;
                                        } while (j < srcNC->Count);
                                    }
                                }
                                dstNC->Count = srcNC->Count;
                            }
                        }
                        i++;
                    } while (i < srcSub->Count);
                }
            }
            dstSub->Count = srcSub->Count;
        }
    }
    IndexAll();                                                   // slot 10
}
#pragma optimize("", on)
