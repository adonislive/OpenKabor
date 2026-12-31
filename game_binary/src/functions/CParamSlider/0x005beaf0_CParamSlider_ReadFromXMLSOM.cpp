class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSlider.h"
// Source shape: the two string arguments are written as const char*, so each CXStr is built in its argument slot

#include "CXStr.h"





#pragma optimize("t", on)

#include "CXMLSOMDocument.h"   // the document (its GetValueObjectId 0x005c4ff0)
// 0x005beaf0 CParamSlider::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3409): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10), then SliderArt (the id of a "SliderDrawTemplate" object,
// CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true
bool CParamSlider::ReadFromXMLSOM(CXMLSOMDocument& doc) {   // 0x005beaf0
    CParamControl::ReadFromXMLSOM(doc); // 0x005bad10
    doc.GetValueObjectId("SliderArt", "SliderDrawTemplate", *(unsigned int*)&SliderArt);   // 0x005c4ff0; 0x0062bfcc; 0x0062b9bc
    return true;
}


#pragma optimize("", on)
