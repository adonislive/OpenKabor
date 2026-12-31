#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0057eb60 CListboxColumnTemplate::CListboxColumnTemplate
// (on the real class -- was the definer's own class ControlData_t, with the stand-ins CSidlMgr_s / a local CSidlManager)
// Constructor with inline SEH, two CXStr members at +0x04 and +0x10
// CXStr constructors zero rep (state 0, 1)
#include "CListboxTemplate.h"
#include "CParamListboxColumn.h"   // the parameter's class
#include "CSidlManager.h"   // FindFrameDraw 0x0059b320
#pragma optimize("t", on)

// 0x0057eb60
CListboxColumnTemplate::CListboxColumnTemplate(CParamListboxColumn* tmpl)
{
    if (tmpl == 0) {
        Header = (CTAFrameDraw*)tmpl;   // the null parameter, stored as is
    } else {
        Sortable = tmpl->Sortable;
        DataType = tmpl->DataType;   // 0x00576140
        Width = tmpl->Width;
        Header = g_pSidlManager->FindFrameDraw(tmpl->Header);   // 0x00809dbc; 0x0059b320
        Heading = tmpl->Heading;   // 0x00576140
    }
}
