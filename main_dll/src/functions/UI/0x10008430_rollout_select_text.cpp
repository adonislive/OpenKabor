#include "UI.h"

// 0x10008430 -- sets the choice by its text or value and draws the rollout again; an unknown one sets the first
void __cdecl rollout_select_text(UIRollout *rollout, const wchar_t *text)
{
    rollout->selected = rollout_find(rollout, text);
    element_draw(rollout);
}
