#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
#pragma inline_depth(0)
void tu_context_005c5ae0(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: CXStr's copy ctor compiled out of line first (as 0x0058d2b0)
#pragma inline_depth()
// 0x005c5ae0 CXMLSOMDocument::FieldParseItemOfClass(CXStr, CXStr, unsigned int&) (Mac, MMOBUGS EQClasses.h:4883): the object id
// ((class << 16) | item) of "<class>:<item>" or of the item in the class: through the schema when no data manager is set
// (CXMLSOMDocumentBase::FieldParseItemOfClass 0x0058cba0), else through the data manager (FieldParseClassItem 0x0058ca90,
// CXMLDataManager::GetXMLData 0x005a9780); a miss sets the error at the cursor (CXStr::PrintString 0x00578110, SetErrorMsgAtCursor
// 0x0058e810)
// Left on purpose: this file declares its own CXMLDataManager / CXMLData (CXMLSOMDocumentBase / CXMLSOMDocument are the headers'),
// with the headers' names and field names, so the symbols agree (why it cannot include CXMLDataManager.h: the note below).
#include "Interlocked.h"
class CXMLData {
public:
    char pad[8];       // +0x00 the vtable, RefCount
    int ClassIdx;      // +0x08
    int ItemIdx;       // +0x0C
};
// Left on purpose (measured): the file never names CXMLDataManager outside this copy, but it calls GetXMLData through
// this document's DataManager (a CXMLDataManager*), so the type must be complete: deleting the copy is a compile error, and including CXMLDataManager.h instead does
// not compile either (it brings CXMLData.h, whose CXMLData clashes with this file's own CXMLData).
class CXMLDataManager {
public:
    CXMLData* GetXMLData(CXStr className, CXStr itemName);   // 0x005a9780
};
#include "CXMLSOMDocumentBase.h"   // the real class
#include "CXMLSOMDocument.h"   // the real class
#pragma optimize("t", on)

bool CXMLSOMDocument::FieldParseItemOfClass(CXStr schemaKey, CXStr schemaPath, unsigned int& resultValue)   // 0x005c5ae0
{
    if (DataManager == 0) {
        int hi, lo;
        if (CXMLSOMDocumentBase::FieldParseItemOfClass(schemaKey, schemaPath, lo, hi)) {   // 0x0058cba0
            resultValue = (lo << 16) | hi;
            return 1;
        }
        {
            CXStr msg;
            msg.PrintString("Couldn't find class:item '%s' reference in FieldParseItemOfClass()", (char*)schemaKey);   // 0x00578110; 0x0062c3f8
            SetErrorMsgAtCursor(msg);                                       // 0x0058e810
            return 0;
        }
    }
    {
        CXStr path, key;
        if (!FieldParseClassItem(schemaKey, path, key)) {                   // 0x0058ca90
            path = schemaPath;
            key = schemaKey;
        }
        CXMLData* data = DataManager->GetXMLData(path, key);                  // 0x005a9780
        if (data) {
            resultValue = (data->ClassIdx << 16) | data->ItemIdx;
            return 1;
        }
        CXStr msg2;
        msg2.PrintString("Couldn't find class:item '%s' reference in FieldParseItemOfClass()", (char*)schemaKey);     // 0x00578110; 0x0062c3f8
        SetErrorMsgAtCursor(msg2);                                          // 0x0058e810
        return 0;
    }
}
#pragma optimize("", on)
