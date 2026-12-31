class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005bf270 CParamSTMLbox::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3552): CParamControl's part (0x005bae30); returns true

#pragma optimize("t", on)



#include "CParamControl.h"
#include "CParamSTMLbox.h"
bool CParamSTMLbox::WriteToXMLSOM(CXMLSOMDocument& arg)   // 0x005bf270
{
    CParamControl::WriteToXMLSOM(arg); // 0x005bae30
    return true;
}
