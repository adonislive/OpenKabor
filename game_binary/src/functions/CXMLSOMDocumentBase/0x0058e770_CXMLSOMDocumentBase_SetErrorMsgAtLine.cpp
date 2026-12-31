// 0x0058e770 CXMLSOMDocumentBase::SetErrorMsgAtLine -- PrintString into the error string (+0x7C)
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
void CXMLSOMDocumentBase::SetErrorMsgAtLine(CXStr strA, int param2, CXStr strB)   // 0x0058e770
{
    ErrorMsg.PrintString("[Line:%d Source:%s] %s",   // 0x0062ae78
        param2, strB.operator char*(), strA.operator char*()); // 0x00577e80 ; 0x00578110
}
#pragma optimize("", on)
