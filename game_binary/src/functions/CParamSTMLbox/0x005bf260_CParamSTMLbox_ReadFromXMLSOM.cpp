class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005bf260 CParamSTMLbox::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3551): CParamControl's part (0x005bad10); returns true

#pragma optimize("t", on)



#include "CParamControl.h"
#include "CParamSTMLbox.h"
bool CParamSTMLbox::ReadFromXMLSOM(CXMLSOMDocument& arg)   // 0x005bf260
{
    CParamControl::ReadFromXMLSOM(arg); // 0x005bad10
    return true;
}
