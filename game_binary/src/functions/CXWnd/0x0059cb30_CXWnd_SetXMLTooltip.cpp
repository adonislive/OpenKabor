#include "CXWnd.h"
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x0059cb30 CXWnd::SetXMLTooltip (MMOBUGS EQClasses.cpp:8764): stores the text as both the XML tooltip and the tooltip
#pragma optimize("gty", on)
void CXWnd::SetXMLTooltip(CXStr text) {
    XmlToolTipText = text;
    ToolTipText = text;
}
#pragma optimize("", on)
