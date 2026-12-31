#include "UI.h"

// 0x10008410 -- sets the choice by its number and draws the rollout again
void __cdecl rollout_select(UIRollout *rollout, int index)
{
    rollout->selected = index;
    element_draw(rollout);
}
