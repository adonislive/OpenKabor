#include "CBazaarSearchWnd.h"
#include "CListWnd.h"
#include <stdlib.h>  // qsort (the real C runtime header)
#include <string.h>  // _stricmp, memcpy, strcpy (the real C runtime header)

extern "C" void  UTF8_strupr(char* src, char* dst, int size);              // 0x0055605b
extern "C" int __cdecl compareStrings(const void*, const void*);   // 0x00404de7; name asc comparator
extern "C" int __cdecl compareStringsReversed(const void*, const void*);   // 0x00404df7; name desc comparator
extern "C" int __cdecl compareIntegers(const void*, const void*);   // 0x00404e07; int asc comparator
extern "C" int __cdecl compareIntegersReversed(const void*, const void*);   // 0x00404e14; int desc comparator




void CBazaarSearchWnd::SortItemList(int sortColumn)   // 0x0040581e
{
    BazaarItemRecord originalItems[100];
    char nameBuffer[0x1900];
    int  priceArray[100];
    char formattedName[64] = {0};

    memcpy(originalItems, Records, 0x3840);  // 0x005c6c50
    InitListArray(); // 0x004054c3

    CListWnd* lw = ItemList;
    int numItems = lw->Lines.count;
    lw->DeleteAll();

    if (sortColumn == 2) {
        memset(nameBuffer, 0, 0x1900);  // 0x005c6810
        { BazaarItemRecord* rp = originalItems; int c = 100; do { rp->Index = -1; rp++; c--; } while (c != 0); }
        if (numItems > 0) {
            char* dst = nameBuffer;
            BazaarItemRecord* src = originalItems;
            sortColumn = numItems;
            do { strcpy(dst, src->PlayerName); src++; dst += 0x40; sortColumn--; } while (sortColumn != 0);  // 0x005c63c0
        }
        if (SortAscending[2] == 0)
            qsort(nameBuffer, numItems, 0x40, compareStrings);  // 0x00404de7; 0x005c6a4b
        else
            qsort(nameBuffer, numItems, 0x40, compareStringsReversed);  // 0x00404df7; 0x005c6a4b
        sortColumn = 0;
        if (0 < numItems) {
            char* np = nameBuffer;
            do {
                for (int k = 0; k < numItems; k++) {
                    if (_stricmp(np, originalItems[k].PlayerName) == 0 && originalItems[k].Index == -1) {  // 0x005ca3d0
                        originalItems[k].Index = sortColumn;
                        break;
                    }
                }
                sortColumn++;
                np += 0x40;
            } while (sortColumn < numItems);
        }
    }
    else if (sortColumn == 0) {
        memset(nameBuffer, 0, 0x1900);  // 0x005c6810
        { BazaarItemRecord* rp = originalItems; int c = 100; do { rp->Index = -1; rp++; c--; } while (c != 0); }
        if (numItems > 0) {
            char* dst = nameBuffer;
            char* srcName = originalItems[0].ItemName;
            sortColumn = numItems;
            do {
                UTF8_strupr(srcName, formattedName, 0x40);   // 0x0055605b
                strcpy(dst, formattedName);  // 0x005c63c0
                srcName += 0x90; dst += 0x40; sortColumn--;
            } while (sortColumn != 0);
        }
        if (SortAscending[0] == 0)
            qsort(nameBuffer, numItems, 0x40, compareStrings);  // 0x00404de7; 0x005c6a4b
        else
            qsort(nameBuffer, numItems, 0x40, compareStringsReversed);  // 0x00404df7; 0x005c6a4b
        sortColumn = 0;
        if (0 < numItems) {
            char* np = nameBuffer;
            do {
                for (int k = 0; k < numItems; k++) {
                    if (_stricmp(np, originalItems[k].ItemName) == 0 && originalItems[k].Index == -1) {  // 0x005ca3d0
                        originalItems[k].Index = sortColumn;
                        break;
                    }
                }
                sortColumn++;
                np += 0x40;
            } while (sortColumn < numItems);
        }
    }
    else if (sortColumn == 1) {
        int ic = 100;
        int* ip = &originalItems[0].Index;
        { int* p = priceArray; int c = 100; do { *p = 0; p++; c--; } while (c != 0); }
        do { *ip = -1; ip += 0x24; ic--; } while (ic != 0);
        if (numItems > 0) {
            int* dst = priceArray;
            BazaarItemRecord* src = originalItems;
            int c = numItems;
            do { *dst = src->Price; src++; dst++; c--; } while (c != 0);
        }
        if (SortAscending[1] == 0)
            qsort(priceArray, numItems, 4, compareIntegers);  // 0x00404e07; 0x005c6a4b
        else
            qsort(priceArray, numItems, 4, compareIntegersReversed);  // 0x00404e14; 0x005c6a4b
        int i = 0;
        if (0 < numItems) {
            int* pp = priceArray;
            do {
                int val = *pp;
                for (int k = 0; k < numItems; k++) {
                    if (val == originalItems[k].Price && originalItems[k].Index == -1) {
                        originalItems[k].Index = i;
                        break;
                    }
                }
                i++; pp++;
            } while (i < numItems);
        }
    }
    else if (sortColumn == 3) {
        int ic = 100;
        int* ip = &originalItems[0].Index;
        { int* p = priceArray; int c = 100; do { *p = 0; p++; c--; } while (c != 0); }
        do { *ip = -1; ip += 0x24; ic--; } while (ic != 0);
        if (numItems > 0) {
            int* dst = priceArray;
            BazaarItemRecord* src = originalItems;
            int c = numItems;
            do { *dst = src->Quantity; src++; dst++; c--; } while (c != 0);
        }
        if (SortAscending[3] == 0)
            qsort(priceArray, numItems, 4, compareIntegers);  // 0x00404e07; 0x005c6a4b
        else
            qsort(priceArray, numItems, 4, compareIntegersReversed);  // 0x00404e14; 0x005c6a4b
        int i = 0;
        if (0 < numItems) {
            int* pp = priceArray;
            do {
                int val = *pp;
                for (int k = 0; k < numItems; k++) {
                    if (val == originalItems[k].Quantity && originalItems[k].Index == -1) {
                        originalItems[k].Index = i;
                        break;
                    }
                }
                i++; pp++;
            } while (i < numItems);
        }
    }

    int i = 0;
    if (0 < numItems) {
        do {
            for (int k = 0; k < numItems; k++) {
                if (originalItems[k].Index == i) {
                    AddItemtoList(originalItems[k].ItemName, originalItems[k].Price, // 0x00405c30
                                               originalItems[k].PlayerName, originalItems[k].ItemID,
                                               originalItems[k].Quantity);
                    break;
                }
            }
            i++;
        } while (i < numItems);
    }
}
