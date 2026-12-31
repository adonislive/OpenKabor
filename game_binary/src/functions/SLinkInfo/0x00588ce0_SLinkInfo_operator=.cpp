
// 0x00588ce0 StmlEl_v1::CopyStyledTextElement, the stand-in for SLinkInfo::operator= (MMOBUGS SLinkInfo::operator=(const SLinkInfo&)):
// copies the link record's type, param, text (CXStr::operator= 0x00576140) and last field; returns the record. ParseSTML 0x005826a0 and
// ParseSTMLTable 0x00584540 copy a parsed link into LinkElements with it.
#pragma optimize("t", on)
#include "CXStr.h"
struct StmlEl_v1 {
    int f0; int f4; CXStr f8; int fC;
    void* CopyStyledTextElement(StmlEl_v1* s);   // 0x00588ce0
};
void* StmlEl_v1::CopyStyledTextElement(StmlEl_v1* s)   // 0x00588ce0
{
    f0 = s->f0;
    f4 = s->f4;
    f8 = *(CXStr*)((int)&s->f8); // 0x00576140
    fC = s->fC;
    return this;
}
#pragma optimize("", on)
