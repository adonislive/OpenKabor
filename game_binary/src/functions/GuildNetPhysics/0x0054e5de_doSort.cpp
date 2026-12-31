#include <string.h>  // _stricmp (the real C runtime header)
#include "EQBBoard.h"   // g_pBBoardList
extern "C" EQBBoard* g_0x007f94b0;  // pintEQBoard

// 0x0054e5de doSort
void __cdecl doSort(short sortCriterion)   // 0x0054e5de
{
    int comparisonResult;
    char* nextNodeString;
    EQBBoard* currentNode;
    EQBBoard* nextNode;
    EQBBoard* nextNodeNext;
    unsigned char currentNodeFlag;
    EQBBoard* oldPrev;

LAB_5e1:
    currentNode = g_pBBoardList;   // 0x007f94b0
LAB_5e7:
    if (currentNode == 0)
        return;
    nextNode = currentNode->next;
    if (nextNode == 0)
        return;
    if (sortCriterion == 0)
        goto LAB_652;
    if (sortCriterion == 1) {
        nextNodeString = nextNode->author;
        comparisonResult = _stricmp(currentNode->author, nextNodeString);  // 0x005ca3d0
        if (comparisonResult == 0)
            goto LAB_652;
        comparisonResult = _stricmp(currentNode->author, nextNodeString);  // 0x005ca3d0
        goto LAB_65f;
    }
    if (sortCriterion == 2) {
        currentNodeFlag = (unsigned char)currentNode->language;
        if (currentNodeFlag == (unsigned char)nextNode->language)
            goto LAB_652;
        if (currentNodeFlag > (unsigned char)nextNode->language)
            goto LAB_66b;
        currentNode = nextNode;
        goto LAB_5e7;
    }
    if (sortCriterion != 3)
        goto LAB_5e7;
    nextNodeString = nextNode->subject;
    if (_stricmp(currentNode->subject, nextNodeString) == 0) {  // 0x005ca3d0
LAB_652:
        comparisonResult = _stricmp(currentNode->time, nextNode->time);  // 0x005ca3d0
        goto LAB_65f;
    }
    comparisonResult = _stricmp(currentNode->subject, nextNodeString);  // 0x005ca3d0
LAB_65f:
    if (comparisonResult > 0) {
LAB_66b:
        nextNodeNext = nextNode->next;
        oldPrev = currentNode->prev;
        if (nextNodeNext != 0)
            nextNodeNext->prev = currentNode;
        if (currentNode->prev != 0)
            currentNode->prev->next = nextNode;
        nextNode->next = currentNode;
        nextNode->prev = oldPrev;
        currentNode->next = nextNodeNext;
        currentNode->prev = nextNode;
        if (currentNode == g_pBBoardList)   // 0x007f94b0
            g_pBBoardList = nextNode;   // 0x007f94b0
        currentNode = g_pBBoardList;   // 0x007f94b0
    } else {
        currentNode = currentNode->next;
    }
    goto LAB_5e7;
}
