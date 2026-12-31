#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a7400 CSliderWnd::OnProcessFrame (Mac, MMOBUGS EQClasses.h:4076; CSliderWnd vtable 0x005eb670 slot 43): returns 0.
// CXWnd::OnBroughtToTop 0x005a7400 (CXWnd vtable slot 46), DrawHeaderBorder 0x005a7400 and the four border functions CButtonWnd::Draw
// 0x00594b00 calls (0x005a7400) are the same code, folded here (compiler_generated.txt); DrawHeaderBorder 0x005a7400 is defined first
extern "C" int __cdecl DrawHeaderBorder() { return 0; }   // 0x005a7400

#include "CXWnd.h"
// CButtonWnd::Draw 0x00594b00 calls four distinct functions here (the binary keeps its four identical call tails apart:
// identical code folded at one address) -- the caller's four names, defined with the same code; fold lines in compiler_generated.txt
extern "C" int __cdecl DrawRadioBorderUp(CXRect a, CXRect b) { return 0; }   // 0x005a7400
extern "C" int __cdecl DrawButtonBorderUp(CXRect a, CXRect b) { return 0; }   // 0x005a7400
extern "C" int __cdecl DrawRadioBorderDown(CXRect a, CXRect b) { return 0; }   // 0x005a7400
extern "C" int __cdecl DrawButtonBorderDown(CXRect a, CXRect b) { return 0; }   // 0x005a7400
int CXWnd::OnBroughtToTop() { return 0; }   // CXWnd vtable 0x005eaa94 slot 46 = 0x005a7400: the same code, folded (compiler_generated.txt fold line)
#include "CSliderWnd.h"
int CSliderWnd::OnProcessFrame() { return 0; }   // CSliderWnd vtable 0x005eb670 slot 43 = 0x005a7400: the same code, folded (compiler_generated.txt fold line)
