#include "CXStr.h"          // before the /Ot line, so the header inline ~CXStr stays /O1 (its copy 0x00402247)
#pragma optimize("t", on)   // eqgame compiled the header inlines ~CParam / ~CParamClass and their deleting dtors /Ot
#include "CParamListboxColumn.h"
// 0x005c18a0 CParamListboxColumn::~CParamListboxColumn (Mac, MMOBUGS EQClasses.h:3282): destroys the column's CXStr members, then the
// CParamClass part (the headers' inline ~CParamClass 0x00597850 / ~CParam 0x005978e0)

#pragma optimize("t", on)
// 0x005c18a0
CParamListboxColumn::~CParamListboxColumn()
{
}
// Link-steering items, NOT recovered source: eqgame's run after this dtor holds
// ??_ECParamListboxColumn. Never called (/OPT:REF drops them); new[] / delete[] of the virtual class make this object emit the ??_E here, in "t".
CParamListboxColumn* tu_context_005c18a0_1(int n) { return new CParamListboxColumn[n]; }   // Link-steering item, NOT recovered source
void tu_context_005c18a0_2(CParamListboxColumn* p) { delete[] p; }                         // Link-steering item, NOT recovered source
#pragma optimize("", on)
