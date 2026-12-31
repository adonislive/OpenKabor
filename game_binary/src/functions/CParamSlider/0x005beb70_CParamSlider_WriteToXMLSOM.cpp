class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSlider.h"

#include "CXMLSOMDocument.h"   // the document (its SetValueObjectId 0x005c5430)

#include "CXStr.h"




#pragma optimize("t", on)

// 0x005beb70 CParamSlider::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3410): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30), then SliderArt (the id of a "SliderDrawTemplate" object,
// CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true
bool CParamSlider::WriteToXMLSOM(CXMLSOMDocument& doc) {   // 0x005beb70
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30
    doc.SetValueObjectId("SliderArt", "SliderDrawTemplate", SliderArt); // 0x005c5430; 0x0062bfcc; 0x0062b9bc
    return true;
}
