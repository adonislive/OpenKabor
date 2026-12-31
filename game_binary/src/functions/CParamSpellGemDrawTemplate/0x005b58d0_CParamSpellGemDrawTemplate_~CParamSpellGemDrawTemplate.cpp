// 0x005b58d0 CParamSpellGemDrawTemplate::~CParamSpellGemDrawTemplate (Mac, MMOBUGS EQClasses.h:3456): empty; the base parts are
// destroyed (the line below)
#pragma optimize("t", on)
#include "CParamSpellGemDrawTemplate.h"

// 0x005b58d0 -- on the header class
CParamSpellGemDrawTemplate::~CParamSpellGemDrawTemplate() {}   // inlines ~CParamClass / ~CParam (the CXStr at +0x1C), calls ~CXMLData 0x005c19d0
#pragma optimize("", on)
