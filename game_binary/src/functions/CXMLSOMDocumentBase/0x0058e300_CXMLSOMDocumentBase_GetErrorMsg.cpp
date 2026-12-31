// 0x0058e300 CXMLSOMDocumentBase::GetErrorMsg (MMOBUGS CXStr GetErrorMsg() const): a copy of ErrorMsg (+0x7C). Zeal hooks it as
// SidlManager__GetParsingErrorMsg; CSidlManager::GetParsingErrorMsg is 0x0059b1f0, which returns its document's GetErrorMsg()
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
CXStr CXMLSOMDocumentBase::GetErrorMsg() const   // 0x0058e300
{
    return ErrorMsg;
}
// Link-steering item, NOT recovered source: eqgame's run after
// GetErrorMsg holds ??_GCXMLSOMDocumentBase. The helper is never called (/OPT:REF drops it); at the default depth the inlined
// copy ctor's vptr store keeps the vtable, so VC6 makes the vtable's ??_G here.
CXMLSOMDocumentBase* tu_context_0058e300_1(const CXMLSOMDocumentBase* p) { return new CXMLSOMDocumentBase(*p); }   // Link-steering item, NOT recovered source
