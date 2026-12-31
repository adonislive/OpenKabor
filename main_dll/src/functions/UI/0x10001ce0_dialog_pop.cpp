#include "UI.h"

// 0x10001ce0 -- closes the dialog: brings back what dialog_push kept. elementUnderMouse is not among it
void __cdecl dialog_pop()
{
    openDialogs--;   // 0x1005e11c
    surface_blit(screenSurface, 0, 0, savedScreens[openDialogs], 0, 0, 0x280, 0x1e0, 0);   // 0x1005e1b0, 0x1005e040, 0x1005e11c
    screenSurface->children = savedElements[openDialogs];   // 0x1005e1b0, 0x1005e0e8, 0x1005e11c
    surface_release(savedScreens[openDialogs]);   // 0x1005e040, 0x1005e11c
    focusedField = savedFocusedFields[openDialogs];   // 0x1005e1bc, 0x1005e060, 0x1005e11c
    pressedElement = savedPressedElements[openDialogs];   // 0x1005e164, 0x1005e070, 0x1005e11c
    hotButton = savedHotButtons[openDialogs];   // 0x1005e03c, 0x1005e050, 0x1005e11c
}
