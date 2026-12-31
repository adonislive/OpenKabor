#include "UI.h"

// 0x100086d0 -- sets how many rows the open list shows beside a scrollbar, and the choice, and draws the rollout again
void __cdecl rollout_set_rows(UIRollout *rollout, short rows, short selected)
{
    rollout->rows = rows;
    rollout->selected = selected;
    element_draw(rollout);
}
