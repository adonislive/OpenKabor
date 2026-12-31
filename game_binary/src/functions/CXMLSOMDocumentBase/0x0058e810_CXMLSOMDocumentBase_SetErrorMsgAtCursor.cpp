// 0x0058e810 CXMLSOMDocumentBase::SetErrorMsgAtCursor -- SetErrorMsgAtLine with the cursor node's file / line
#include "Interlocked.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
void CXMLSOMDocumentBase::SetErrorMsgAtCursor(CXStr errorMessage)   // 0x0058e810
{
    SetErrorMsgAtLine(errorMessage,                         // 0x0058e770
                 Cursor().Node.operator->()->SourceLine,   // 0x0058b510 ; 0x0058bbc0
                 Cursor().Node.operator->()->SourceFile);
}
#pragma optimize("", on)
