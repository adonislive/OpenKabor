// 0x005c0e10 CParamSuiteDefaults::CParamSuiteDefaults (Mac, MMOBUGS EQClasses.h:3563): CParamClass's constructor (0x005b2540), then
// class index 35, the name "SuiteDefaults", DefaultWindowDrawTemplate and the six cursor ids 0. The file also defines
// ~CParamSuiteDefaults (MMOBUGS EQClasses.h:3566), whose copy is the binary's 0x005c0ea0, and its object gives the deleting dtor 0x005c0e80
// On the real CParamClass.h, so ~CParamSuiteDefaults written here inlines ~CParamClass / ~CParam as the binary's 0x005c0ea0 (fold
// line) and the ctor's unwind calls ~CParamClass 0x00597850.

#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

#pragma optimize("t", on)   // CParamClass.h's inline dtors are made here, in the binary's /Ot form (as their ctor files)
#include "CParamSuiteDefaults.h"   // the real class

// 0x005c0e10
CParamSuiteDefaults::CParamSuiteDefaults() {
    ClassIdx = 0x23;                            // CXMLData +0x08
    ClassName = "SuiteDefaults";                    // CXMLData +0x14: CXStr::operator=(const char*) 0x00576190; 0x0062b8cc
    DefaultWindowDrawTemplate = 0; CursorDefault = 0; CursorResizeNS = 0; CursorResizeEW = 0;
    CursorResizeNESW = 0; CursorResizeNWSE = 0; CursorDrag = 0;
}

// ~CParamSuiteDefaults: its copy here is the binary's 0x005c0ea0 (~CParamClass's body; compiler_generated.txt fold line)
CParamSuiteDefaults::~CParamSuiteDefaults() {
}

#pragma optimize("", on)
