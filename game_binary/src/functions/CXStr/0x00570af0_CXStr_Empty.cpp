// 0x00570af0 CXStr::Empty: frees the string and clears rep. The 16 implicit destructors with its bytes fold on it (name_va.txt)
#include "CXStr.h"   // above the "t" pragma, and the headers below as 0x00570c10 has them, for ~CScrollbarTemplate's copy
#include "CButtonDrawTemplate.h"
#include "CTAFrameDraw.h"
#include "CUITextureInfo.h"
#pragma optimize("t", on)
#include "CScrollbarTemplate.h"
// 0x00570af0
inline void CXStr::Empty() {   // 0x00570af0 (the body inline here, so its out-of-line copy is pick-any and ICF-folds
    if (rep) FreeRep(rep);   //  with the classes' implicit dtors that have its bytes; emitted through the helper below)
    rep = 0;
}
#pragma inline_depth(0)
void tu_context_00570af0(CXStr* s) { s->Empty(); }   // emits the inline body out of line (REF drops it)
// Link-steering item, NOT recovered source: eqgame has ??1CScrollbarTemplate 0x00570b10 right after
// this function; this object loads before its other emitters (0x00570c10, 0x00599eb0), so emitting it here keeps that copy here
void tu_context_00570af0_2(CScrollbarTemplate* p) { p->CScrollbarTemplate::~CScrollbarTemplate(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
