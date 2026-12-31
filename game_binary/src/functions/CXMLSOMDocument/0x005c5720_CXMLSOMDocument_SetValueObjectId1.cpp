#include "CXStr.h"
#pragma optimize("t", on)   // /Ot from here: CXStr's array-deleting dtor ??_ECXStr (made at the first delete[] of a CXStr) takes the binary's /Ot form (CXStr checklist item 15)
// 0x005c5720 CXMLSOMDocument::SetValueObjectId(CXStr, CXStr, ArrayClass2<unsigned int>&) (Mac): writes the object ids' item names
// as a string array (each as SetValueObjectId 0x005c5430 finds it: CXMLDataManager::GetXMLData 0x005a9720, GetClassIdx 0x005a98a0,
// IsDerivedFrom 0x005aa0e0; appended by ArrayClass2<CXStr>::SetElementIdx 0x005787b0), by SetValue 0x0058d440; a miss sets the
// error (CXStr::PrintString 0x00578110, SetErrorMsg 0x0058e2a0)
// Source shape: ChoicesHashTable's dtor runs Reset (0x0058a260): inline on the success path, called on the error paths (its note
// below).
#include "Interlocked.h"
#include "CXMLSOMDocument.h"
#include "CXMLDataManager.h"
#include "CXMLData.h"
#pragma optimize("t", on)
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct ChoicesHashTable {
    int PageSize;     // +0x00
    int PageMask;         // +0x04
    int PageShift;        // +0x08
    CXStr** Pages;   // +0x0C
    int Count;     // +0x10
    int PageCount;        // +0x14
    char Valid; // +0x18
    ChoicesHashTable(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840: ArrayClass2.h's init, declined into its out-of-line copy here as in the original (no knob: N=0-24 identical, 32 differs)
    // The dtor runs ArrayClass2<CXStr>::Reset (0x0058a260). Inline-budget weight
    // (measured): 4 self-stores (no code) make the main inline the dtor at every site but decline Reset on the
    // error paths (a call to 0x0058a260) as the binary does; 1 = Reset inlined everywhere (1051 B), 2-3 = 973 B, 4-12 = 949 B
    // identical, 16+ = 897 B.
    ~ChoicesHashTable() { PageCount = PageCount; PageCount = PageCount; PageCount = PageCount; PageCount = PageCount; ((ArrayClass2<CXStr>*)this)->Reset(); }   // 0x0058a260
};
bool CXMLSOMDocument::SetValueObjectId(CXStr propertyName, CXStr xmlTypeName, ArrayClass2<unsigned int>& collRef)   // 0x005c5720
{
    ArrayClass2<unsigned int>* xmlDataCollection = &collRef;
    if (DataManager == 0) {
        SetErrorMsg(CXStr("No parameter pointer"));                            // 0x0058e2a0; 0x0062c3e0
        return 0;
    }
    ChoicesHashTable choicesHashTable(0x20);
    int itemIndex = 0;
    CXMLData* xmlData;
    while (itemIndex < xmlDataCollection->Count) {
        {
            // Left on purpose (measured): the unsigned int array read as ArrayClass2<int> (GetElementRefIdx
            // 0x00591cd0, the binary's int copy); called on the array itself the link leaves ArrayClass2<unsigned int>'s GetElementRefIdx
            // unresolved.
            unsigned int xmlDataId = ((ArrayClass2<int>*)xmlDataCollection)->GetElementRefIdx(itemIndex);   // 0x00591cd0
            CXMLDataManager* dataManager = DataManager;
            xmlData = dataManager->GetXMLData(xmlDataId >> 0x10,
                                                      xmlDataId & 0xffff);   // 0x005a9720
            if (xmlData == 0) {
                CXStr result;
                result.PrintString("Couldn't find parameter %x",   // CXStr::PrintString 0x00578110; 0x0062c3c4
                             xmlDataCollection->Pages[itemIndex >> xmlDataCollection->PageShift][itemIndex & xmlDataCollection->PageMask]);
                SetErrorMsg(result);                                 // 0x0058e2a0
                return 0;
            }
            {
                CXStr choiceText;
                CXStr* lhs = &xmlData->ClassName;
                if (*lhs == xmlTypeName) {
                    choiceText = xmlData->ItemName;
                } else {
                    int hash = DataManager->GetClassIdx(xmlTypeName);   // 0x005a98a0
                    if (DataManager->IsDerivedFrom(hash, // 0x005aa0e0
                            xmlDataCollection->Pages[itemIndex >> xmlDataCollection->PageShift][itemIndex & xmlDataCollection->PageMask] >> 0x10) == 0) {
                        CXStr result;
                        result.PrintString("Class name mismatch: %s != %s",   // CXStr::PrintString 0x00578110; 0x0062c3a4
                                     (char*)xmlData->ClassName, (char*)xmlTypeName);
                        SetErrorMsg(result);                                 // 0x0058e2a0
                        return 0;
                    }
                    choiceText = xmlData->ClassName;
                    choiceText += ':';
                    choiceText += xmlData->ItemName;
                }
                ((ArrayClass2<CXStr>*)&choicesHashTable)->SetElementIdx(choicesHashTable.Count, choiceText);   // 0x005787b0
            }
            itemIndex++;
        }
    }
    return SetValue(propertyName, *(ArrayClass2<CXStr>*)&choicesHashTable);   // 0x0058d440
}
#pragma optimize("", on)
