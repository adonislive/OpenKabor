#include "CXWnd.h"
// 0x005756f0 CXWnd::SetKeyTooltip: sets the tooltip to the XML tooltip plus "<key>" (GetKeypressDescription 0x00501eaa of the
// primary key, or of the alternate when the primary is negative), when that key is above 0.
// Source shape: local = GetXMLTooltip() 0x005757f0 and the += of the description begin each object's life after its call
// returns, so the EH state is set after each call, as in the original.

#include "Interlocked.h"


#include "CXStr.h"

// cdecl free function returning CXStr by value (hidden return ptr first arg)
CXStr GetKeypressDescription(int keyCode);   // the definer's declaration (?GetKeypressDescription@@YA?AVCXStr@@H@Z, 0x00501eaa)



#pragma optimize("t", on)
void CXWnd::SetKeyTooltip(int primaryKey, int alternateKey)   // 0x005756f0 (Mac, MMOBUGS SetKeyTooltip(int, int))
{
    CXStr local = ((const CXWnd*)this)->GetXMLTooltip();   // 0x005757f0

    int key = primaryKey;
    if (primaryKey < 0) key = alternateKey;

    if (key > 0) {
        if (local.rep != 0 && ((int*)local.rep)[2] > 0) {
            ((CXStr*)(&local))->operator+=(" "); // 0x00577310; 0x005fbefc
        }
        ((CXStr*)(&local))->operator+=("<"); // 0x00577310; 0x0062a94c

        ((CXStr*)(&local))->operator+=(*(CXStr*)&(GetKeypressDescription(key))); // 0x005770d0, 0x00501eaa (the definer's name)

        ((CXStr*)(&local))->operator+=((const char*)">"); // 0x00577310; 0x005fbb8c

        SetTooltip(*(CXStr*)&(local));
    }
}
#pragma optimize("", on)
