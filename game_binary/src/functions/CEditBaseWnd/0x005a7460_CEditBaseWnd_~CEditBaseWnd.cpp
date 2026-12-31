
// 0x005a7460 CEditBaseWnd::~CEditBaseWnd (Mac, MMOBUGS EQClasses.h:1570): destroys the ten link strings (+0x1DC) and the input text (+0x110), CXStr
// each, and the CXWnd base (~CXWnd 0x005711e0)
#include "CXStr.h"
#pragma optimize("t", on)
#include "CEditBaseWnd.h"
CEditBaseWnd::~CEditBaseWnd() {   // 0x005a7460
}
#pragma optimize("s", on)
