// 0x005c3da0 CIMECandidateList::GetIMECandidateList (our name): the IME's candidate list for the window, in a new buffer of the size
// the IME asks for (ImmGetContext 0x005c5f48, ImmGetCandidateListW 0x005c5f60 twice, operator new 0x005c675d, ImmReleaseContext
// 0x005c5f36), or 0 when the window has no IME context; the caller frees it

extern "C" void* __stdcall ImmGetContext(void* hwnd);
extern "C" int __stdcall ImmGetCandidateListW(void* himc, int dwIndex, void* lpCandList, int dwBufLen);
extern "C" int __stdcall ImmReleaseContext(void* hwnd, void* himc);


#pragma optimize("t", on)
#include "CIMECandidateList.h"
void* CIMECandidateList::GetIMECandidateList()   // 0x005c3da0
{
    void* hImc = ImmGetContext(hwnd);   // 0x005c5f48
    void* candidateList = 0;
    if (hImc) {
        int bufferLength = ImmGetCandidateListW(hImc, 0, 0, 0);   // 0x005c5f60
        candidateList = ::operator new(bufferLength);  // 0x005c675d
        ImmGetCandidateListW(hImc, 0, candidateList, bufferLength);   // 0x005c5f60
        ImmReleaseContext(hwnd, hImc);   // 0x005c5f36
    }
    return candidateList;
}
#pragma optimize("", on)
