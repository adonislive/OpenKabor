// 0x0043bec9 EQ_3DView_UpdateRects
// s18_c16 = s18_c15 with the two inner walker locals deleted: both arrays are indexed by
//   buffSlotRect and c2 synthesizes the walkers.
//   Why now: c15's block 8 shows the preheader emitting rectBase->iconRect and stateBase->
//   stateWalker FIRST and buffSlotRect LAST, so ECX still holds slotRect at the loop top and c2
//   jumps past the reload (`jmp 0x43c002`, +2B) instead of falling through as the original does.
//   Cause is c2's emission rule: source-level inits are emitted first
//   in DECLARATION order, synthesized-IV inits FOLLOW. The original's order is
//   slotRect, X, iconRect, stateWalker (+0x011c..+0x0131) -- which requires slotRect to be the
//   ONLY source local there, with X and both walkers synthesized.
//   s18_c08 tested this exact shape and collapsed to +23B -- but that was BEFORE the import CSE
//   s18_c14 removed that competitor by declaring the in-loop SetRect as a plain fn-ptr global,
//   so the walker-free shape is worth re-testing here. (Re-test of a DO NOT entry, one compile.)

#include "EQ_Main.h"

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);  // 0x005e32b0 SetRect (was also the pointer g_0x005e32b0_p for the two in-loop calls)

#include "EQ_Overlay.h"
struct R { int l, t, r, b; };

#include "EQ_3DView.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_3DView::UpdateRects()   // 0x0043bec9
{
    SetRect(DestRect, g_viewport_left, g_viewport_top, g_viewport_right, g_viewport_bottom); // 0x005e32b0
    SetRect(SourceRect, g_viewport_left, g_viewport_top, g_viewport_right, g_viewport_bottom); // 0x005e32b0
    DelButtons(); // 0x0046a4a6

    Buttons = 0;

    if (g_ScreenMode == 2) {
        int affectX, affectY, affectWidth, buffIconHeight;
        { InitializeOverlayProperties_t* p = &g_pEQMain->AffectWin; p->Changed = 0; affectX = p->X; }
        { InitializeOverlayProperties_t* p = &g_pEQMain->AffectWin; p->Changed = 0; affectY = p->Y; }
        { InitializeOverlayProperties_t* p = &g_pEQMain->AffectWin; p->Changed = 0; affectWidth = p->Width; }
        { InitializeOverlayProperties_t* p = &g_pEQMain->AffectWin; p->Changed = 0; buffIconHeight = p->Height; }
        int buffColumnsPerRow = (buffIconHeight - 4) / 0x28;
        int buffTotalRows = (affectWidth - 4) / 0x28;
        int globalBuffIndex = 0;
        int rowIndex = 0;
        int totalBuffSlots;


            if (rowIndex < buffTotalRows) {
            int rowYIndex = 0;
            do {
                int columnIndex = 0;
                int buffRowYPos = affectWidth - 0x2a + affectX - rowYIndex * 0x28;
                if (0 < buffColumnsPerRow) {
                    while (columnIndex < buffColumnsPerRow) {

                        int buffSlotRect = rowIndex * buffColumnsPerRow + columnIndex;
                        int buffXPosition = affectY + 2 + columnIndex * 0x28;
                        globalBuffIndex = buffSlotRect;
                        // Zero-byte device: identical arms that begin with the slot test;
                        // c2 deletes this branch and its compare after register allocation. It puts a buffXPosition
                        // reference in this block, so the X walker outranks the SetRect import web and takes EBX
                        // (lets all 7 calls use the real import).
                        if (buffXPosition > 1) {
                            if (0xf < buffSlotRect) goto LAB_c092;
                        } else {
                            if (0xf < buffSlotRect) goto LAB_c092;
                        }
                        if (BuffActive[buffSlotRect] != 0 && buffRowYPos > affectX
                            && buffXPosition < buffIconHeight - 0x28 + affectY) {
                            SetRect(BuffRects[buffSlotRect], buffRowYPos, buffXPosition, buffRowYPos + 0x28, buffXPosition + 0x28); // 0x005e32b0
                            AddButton(buffSlotRect, BuffRects[buffSlotRect], -1, -1, 0, 0); // 0x0046a401
                        }
                        columnIndex++;

                    }
                }
                if (0xf < globalBuffIndex) break;
                rowIndex++;
                rowYIndex++;

            } while (rowIndex < buffTotalRows);
            }

    LAB_c092:
        if (buffTotalRows * buffColumnsPerRow < 0x10) {
            R* currentRect = (R*)BuffRects[buffTotalRows * buffColumnsPerRow];
            int remainingSlots = 0x10 - buffTotalRows * buffColumnsPerRow;
            do {
                SetRect((int*)currentRect, -1, -1, -1, -1); // 0x005e32b0
                currentRect++;
                remainingSlots--;
            } while (remainingSlots != 0);
        }
    } else {
        int i = 0;
        R* buffSlotRect = (R*)BuffRects[0];
        int y = 0;
        int* buffStateIterator = &BuffActive[0];
        do {
            if (*buffStateIterator != 0) {
                SetRect((int*)buffSlotRect, 0x1df, y, 0x207, y + 0x27); // 0x005e32b0
                AddButton(i, (int*)buffSlotRect, -1, -1, 0, 0); // 0x0046a401
            }
            y += 0x28;
            i++;
            buffStateIterator++;
            buffSlotRect++;
        } while (y < 0x140);

        i = 0;
        R* buffSlotRect2 = (R*)BuffRects[8];
        int* buffStateIterator2 = &BuffActive[8];
        do {
            int yPosition = i * 0x28;
            if (*buffStateIterator2 != 0) {
                SetRect((int*)buffSlotRect2, 0x1b7, yPosition, 0x1df, yPosition + 0x27); // 0x005e32b0
                AddButton(i + 8, (int*)buffSlotRect2, -1, -1, 0, 0); // 0x0046a401
            }
            i++;
            buffStateIterator2++;
            buffSlotRect2++;
        } while (i < 8);
    }

    SetRect(BarRect, 0x77, 0, 0xf0, 0x38); // 0x005e32b0
}
