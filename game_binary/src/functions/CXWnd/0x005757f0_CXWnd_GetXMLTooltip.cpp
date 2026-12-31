#include "Interlocked.h"

// 0x005757f0 CXWnd::GetXMLTooltip() const -- by value as CXWnd.h declares it (PPC GetXMLTooltip() const); XmlToolTipText copied out
// through CXStr.h's inline copy constructor (its AddRef) straight into the hidden result (0x005757f0)
#pragma optimize("t", on)
#include "CXWnd.h"
// 0x005757f0
CXStr CXWnd::GetXMLTooltip() const
{
    return XmlToolTipText;
}
