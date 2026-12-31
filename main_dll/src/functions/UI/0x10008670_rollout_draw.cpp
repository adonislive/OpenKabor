#include "UI.h"
#include "TextStyles.h"

// 0x10008670 -- a closed rollout: draws the text of its choice. An open one: shows its list, takes the new choice and closes the rollout
void __cdecl rollout_draw(UIRollout *rollout)
{
    if (rollout->open == 0)
        text_draw(rollout->parent, rollout->area.left + 0x14, rollout->area.top + 1, TEXTCOLOR_BLUE,
            rollout_get_text(rollout, rollout->selected), TEXTSIZE_NORMAL, 0);
    else {
        rollout->selected = rollout_open(rollout);
        rollout->open = 0;
        element_draw(rollout);
    }
}
