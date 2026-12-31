#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005c5430 CXMLSOMDocument::SetValueObjectId(CXStr, CXStr, unsigned int) (Mac, MMOBUGS EQClasses.h:4885): writes the object id's
// item name (CXMLDataManager::GetXMLData 0x005a9720), as "<class>:<item>" when the item's class only derives from the one asked
// for (GetClassIdx 0x005a98a0, IsDerivedFrom 0x005aa0e0), by SetValue 0x0058d0e0; with no data manager it sets the error
// (SetErrorMsg 0x0058e2a0), on the other misses it prints the error into a local string (CXStr::PrintString 0x00578110)
// Source shape: four early returns.
#include "Interlocked.h"
#pragma optimize("t", on)
#pragma optimize("y", off)
#pragma inline_depth(0)
void tu_context_005c5430(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
#include "CXMLSOMDocument.h"
#include "CXMLDataManager.h"
#include "CXMLData.h"

bool CXMLSOMDocument::SetValueObjectId(CXStr propertyName, CXStr xmlTypeName, unsigned int xmlDataId)   // 0x005c5430
{
    CXStr fullPropertyPath;
    CXMLDataManager* xmlDataManager = DataManager;
    if (xmlDataManager == 0) {
        SetErrorMsg(CXStr("No parameter pointer"));                                // 0x0058e2a0; 0x0062c3e0
        return 0;
    }
    CXMLData* xmlData = xmlDataManager->GetXMLData(xmlDataId >> 0x10, xmlDataId & 0xffff);   // 0x005a9720
    if (xmlData == 0) {
        CXStr result;
        result.PrintString("Couldn't find parameter %x", xmlDataId);   // CXStr::PrintString 0x00578110; 0x0062c3c4
        return 0;
    }
    if (xmlData->ClassName == xmlTypeName) {
        fullPropertyPath = xmlData->ItemName;
    } else {
        int hash = DataManager->GetClassIdx(xmlTypeName);                  // 0x005a98a0
        if (DataManager->IsDerivedFrom(hash, xmlDataId >> 0x10)) {         // 0x005aa0e0
            fullPropertyPath = xmlData->ClassName;
            fullPropertyPath += ':';
            fullPropertyPath += xmlData->ItemName;
        } else {
            CXStr result;
            result.PrintString("Class name mismatch: %s != %s", (char*)xmlData->ClassName, (char*)xmlTypeName);   // CXStr::PrintString 0x00578110; 0x0062c3a4
            return 0;
        }
    }
    return SetValue(propertyName, fullPropertyPath);                    // 0x0058d0e0
}
