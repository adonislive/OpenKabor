#include "CEditWnd.h"
// 0x005a3f00 CEditWnd::ReplaceSelection (Mac, MMOBUGS): puts the string in place of the selection

extern "C" unsigned short __cdecl towlower(unsigned short);  // 0x005ca4c1 _towlower (the library_names.h prototype, wchar_t = unsigned short)
extern "C" unsigned short __cdecl towupper(unsigned short);  // 0x005c77a2 _towupper (the library_names.h prototype, wchar_t = unsigned short)

#include "CXStr.h"



#pragma optimize("t", on)
void CEditWnd::ReplaceSelection(CXStr s, bool flag)   // 0x005a3f00
{
    int i = 0;
    if ((WindowStyleFlags & 0x200000) != 0) {
        return;
    }

    if (flag) {
        FilterInputStr(s); // 0x005a3e30
    }
    int maxLen = 100000;
    if (MaxChars > 0) maxLen = MaxChars;

    int newCaret = ConvertIndexPrintableToTagged(Caret_Start); // 0x005a4780

    int sel60 = Text.rep ? *(int*)(Text.rep + 8) : 0;
    if (Caret_Start == sel60) {
        int textLen = InputText.rep ? *(int*)(InputText.rep + 8) : 0;
        int sLen = s.rep ? *(int*)(s.rep + 8) : 0;
        if (sLen + textLen <= maxLen) {
            InputText += s;
        }
        newCaret = InputText.rep ? *(int*)(InputText.rep + 8) : 0;
    } else {
        int tagDiff = ConvertIndexPrintableToTagged(Caret_End) - ConvertIndexPrintableToTagged(Caret_Start); // 0x005a4780
        int textLen = InputText.rep ? *(int*)(InputText.rep + 8) : 0;
        int sLen = s.rep ? *(int*)(s.rep + 8) : 0;
        if ((sLen - tagDiff) + textLen <= maxLen) {
            CXStr tmp = InputText.Left(ConvertIndexPrintableToTagged(Caret_Start)); // 0x005a4780
            tmp += s;
            newCaret = tmp.rep ? *(int*)(tmp.rep + 8) : 0;
            tmp += InputText.Mid(ConvertIndexPrintableToTagged(Caret_End), -1); // 0x005a4780
            InputText = tmp;
        }
    }

    if (flag && FilterMode == 1) {
        i = 0;
        while (true) {
            int len = InputText.rep ? *(int*)(InputText.rep + 8) : 0;
            if (i >= len) break;
            short charCode = ((CXStr*)&InputText)->GetUnicode(i);   // 0x005762c0
            InputText.SetUnicode(i, ((int (__cdecl*)(unsigned short))towlower)(charCode));  // 0x005ca4c1; int result as the stand-in; cast kept on purpose (measured): without it the code differs
            if (i == 0) {
                InputText.SetUnicode(0, ((int (__cdecl*)(unsigned short))towupper)(charCode));  // 0x005c77a2; int result as the stand-in; cast kept on purpose (measured): without it the code differs
            }
            i++;
        }
    }

    ProcessText(); // 0x005a2a00
    int printable = ConvertIndexTaggedToPrintable(newCaret); // 0x005a47d0
    Caret_Start = printable;
    Caret_End = printable;
    if (ParentWnd) {
        ParentWnd->WndNotification(this, 0xd, 0);
    }
}
#pragma optimize("", on)
