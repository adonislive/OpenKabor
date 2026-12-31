#include "CStmlWnd.h"
// 0x00584220 CStmlWnd::ParseSTMLHead (Mac ParseSTMLHead(CXStr))
// tagStream / tagName / titleText have real inline destructors (EH funclets lea ecx,[ebp-0x14] / [ebp-0x18] /
// [ebp-0x1c]). The loop is a goto loop with getNext inside the strings' block, so the destructors run at the
// backward goto and their rep = 0 stores are kept. titleText's destructor writes rep = 0 in both arms (one store
// after merging); that extra reference gives it the frame weight to sit above localPos, as in the original.

#include "CXStr.h"




typedef int (__cdecl *CheckFunc_ht)(int);


#pragma optimize("t", on)

void CStmlWnd::ParseSTMLHead(CXStr text)   // 0x00584220
{
    int limit = text.rep ? ((int*)text.rep)[2] : 0;
    int pos = 0;

    unsigned short currentChar = this->GetThisChar(pos, text);   // 0x00582640
    {
        goto testPos;
    nextChar:
        currentChar = this->GetNextChar(&pos, text);   // 0x005825b0
    testPos:
        if (pos >= limit) goto done;
        if (currentChar != 0x3c) goto nextChar;  // '<'
        CXStr tagStream;
        {
        int localPos;
        this->GetNextChar(&pos, text);   // 0x005825b0
        this->FastForwardToEndOfTag(text, &tagStream, &pos, 0x3e);   // 0x00582250

        CXStr tagName;
        localPos = 0;
        (this->*(unsigned short (CStmlWnd::*)(CXStr, CXStr*, int*, CheckFunc_ht, char))&CStmlWnd::GetNextTagPiece)(tagStream, &tagName, &localPos, (CheckFunc_ht)CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00584130; 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

        if (((CXStr*)(&tagName))->operator==((unsigned char*)"TITLE")) {  // "TITLE"; 0x00576cc0; 0x0062abd4
            CXStr titleText;

            currentChar = this->GetNextChar(&pos, text);   // 0x005825b0
            while (currentChar != 0x3c) {
                titleText.operator+=(currentChar);   // 0x005774c0
                currentChar = this->GetNextChar(&pos, text);   // 0x005825b0
            }
            this->GetNextChar(&pos, text);   // 0x005825b0

            if (tagStream.rep) tagStream.FreeRep(tagStream.rep);   // 0x00575dc0
            tagStream.rep = 0;
            if (tagName.rep) tagName.FreeRep((int)tagName.rep);   // 0x00575dc0
            tagName.rep = 0;

            this->FastForwardToEndOfTag(text, &tagStream, &pos, 0x3e);   // 0x00582250
            localPos = 0;
            tagStream.GetUnicode(0);   // 0x005762c0

            (this->*(unsigned short (CStmlWnd::*)(CXStr, CXStr*, int*, CheckFunc_ht, char))&CStmlWnd::GetNextTagPiece)(tagStream, &tagName, &localPos, (CheckFunc_ht)CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00584130; 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

            if (((CXStr*)(&tagName))->operator==((unsigned char*)"/TITLE")) {  // "/TITLE"; 0x00576cc0; 0x0062abcc
                SetWindowTextA(titleText);   // slot 59
            }
        }
        }
        goto nextChar;
    }
done:
    ;
}
