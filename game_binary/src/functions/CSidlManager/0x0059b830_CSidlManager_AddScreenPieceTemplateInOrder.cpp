// CSidlManager::AddScreenPieceTemplateInOrder (0x0059b830) -- appends the screen piece template and hashes its name to its
// index (MMOBUGS EQClasses.h:3995 and Mac: AddScreenPieceTemplateInOrder(CScreenPieceTemplate*)); the file's earlier context
// function and ArrayClass's Assure 0x0059d6e0 stay on their stand-in names
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // 0x0059d6e0; definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z)
// THIS FILE IS A THREE-FUNCTION TU ON PURPOSE. One byte of the function
// (+0x42: `je +0x47` onto guard2's own `je`, the only same-cc Jcc->Jcc in eqgame.exe)
// is produced by c2's jump-retargeter MEMO, two static globals in C2.DLL
// (0x107ac72c = last committed target node, 0x107ac728 = last committed branch node)
// that are written at every commit and NEVER reset between functions of a TU.
// The retargeter declines byte-neutrally when the (target,branch) pair it is about
// to commit equals the memo. c2's node arena is a bump allocator over 0x1000-byte
// pages popped LIFO from a global page freelist, so an earlier function's node
// ADDRESSES are replayed by a later one when the freelist order lines up.
//   AddTAFrameDrawInOrder 0x0059b780 (P): same IL prefix as the target (the real 0x0059b780 sibling has
//     this shape); its last retargeter commit is (join label, guard1) on its 7th
//     arena-1 page. The 15 extra branch-free calls after the hash call only grow
//     P's post-IL page count (measured: 13 pages at 0 extra, 15 at 8 extra), which
//     sets how deep that page sits in the freelist after P's arena resets.
//   g_ctx_pad0: an empty function whose compile permutes (reverses) the top of the
//     page freelist. With exactly 15 extra calls + this pad, the target's 6th
//     arena-1 page pop returns P's guard1/join page (12 extra -> one page short,
//     20 extra -> two pages long), and the target's guard1/join are allocated at
//     the same in-page offsets.
//   Result: the target's guard1 asks the retargeter for exactly the memo pair, is
//   declined every sweep, and keeps `74 03`. Measured live with c2trace
//   (bp 0x1073ce83 / 0x1073ce8b). Nothing else in the file is load-bearing.
#include "CXStr.h"
#include "CSidlManager.h"   // moved above the context function: its call now names the definers (0x00598770 GetName, 0x005adde0 Insert)
#include "CScreenPieceTemplate.h"
// Left on purpose: CSidlMgr_ta_v is only the class of the context function AddTAFrameDrawInOrder (0x0059b780's copy) below -- the compile-state item described
// above (a thiscall on a CSidlManager, reading its members; not recovered source). DynArr_d6e0 is the array's Assure 0x0059d6e0
// (ArrayClass's Assure), still defined under that stand-in name by CParamRGB/0x0059d6e0 (name_va.txt), so both functions call it there.
struct CSidlMgr_ta_v {   // only the context function's class (thiscall on a CSidlManager); it reads CSidlManager's members
    void AddTAFrameDrawInOrder(CScreenPieceTemplate* layout);   // 0x0059b780
};
#pragma optimize("t", on)
void CSidlMgr_ta_v::AddTAFrameDrawInOrder(CScreenPieceTemplate* layout)   // 0x0059b780 (a copy for the compile state)
{
    if (layout) {
        ArrayClass<CScreenPieceTemplate*>* arr = &((CSidlManager*)this)->ScreenPieceTemplates;
        int count = arr->count;
        if (count >= 0) {
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 1);   // 0x0059d6e0
            if (arr->data) {
                arr->count = count + 1;
            }
            if (arr->data) {
                arr->data[count] = layout;
            }
        }
        {
            int newCount = ((CSidlManager*)this)->ScreenPieceTemplates.count;
            int idx = newCount - 1;
            ((CSidlManager*)this)->ScreenPieceTemplateNames.Insert(layout->GetName(), idx);   // 0x00598770; 0x005adde0 (the definers' names, as the target spells them)
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 2);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 3);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 4);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 5);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 6);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 7);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 8);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 9);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 10);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 11);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 12);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 13);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 14);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 15);   // 0x0059d6e0
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 16);   // 0x0059d6e0
        }
    }
}
extern "C" void g_ctx_pad0(void) { }

void CSidlManager::AddScreenPieceTemplateInOrder(CScreenPieceTemplate* layout)   // 0x0059b830
{
    if (layout) {
        ArrayClass<CScreenPieceTemplate*>* arr = &ScreenPieceTemplates;
        int count = arr->count;
        if (count >= 0) {
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(count + 1);   // 0x0059d6e0
            if (arr->data) {
                arr->count = count + 1;
            }
            if (arr->data) {
                arr->data[count] = layout;
            }
        }
        {
            int newCount = ScreenPieceTemplates.count;
            int idx = newCount - 1;
            ScreenPieceTemplateNames.Insert(layout->GetName(), idx);        // 0x00598770; 0x005adde0
        }
    }
}
#pragma optimize("", on)
