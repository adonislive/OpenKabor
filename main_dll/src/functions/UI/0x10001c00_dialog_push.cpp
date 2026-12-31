#include "UI.h"

// 0x10001c00 -- opens a dialog: keeps the screen's picture, its elements and what had the focus, and begins with an empty list of elements. More
// than three dialogs at a time end the program
void __cdecl dialog_push()
{
    if (openDialogs == 3) {   // 0x1005e11c
        showErrorMessageAndExit(eqText.strings[ERROR_BLOWN_STACK]);   // 0x1007ff60
        return;
    }
    savedFocusedFields[openDialogs] = focusedField;   // 0x1005e060, 0x1005e11c, 0x1005e1bc
    savedPressedElements[openDialogs] = pressedElement;   // 0x1005e070, 0x1005e11c, 0x1005e164
    savedHotButtons[openDialogs] = hotButton;   // 0x1005e050, 0x1005e11c, 0x1005e03c
    focusedField = 0;   // 0x1005e1bc
    pressedElement = 0;   // 0x1005e164
    hotButton = 0;   // 0x1005e03c
    elementUnderMouse = 0;   // 0x1005e168
    savedScreens[openDialogs] = surface_create(0x280, 0x1e0, 0x10);   // 0x1005e040, 0x1005e11c
    surface_blit(savedScreens[openDialogs], 0, 0, screenSurface, 0, 0, 0x280, 0x1e0, 0);   // 0x1005e040, 0x1005e11c, 0x1005e1b0
    savedElements[openDialogs] = screenSurface->children;   // 0x1005e0e8, 0x1005e11c, 0x1005e1b0
    initializeLinkedList(&screenSurface->children);   // 0x1005e1b0
    openDialogs++;   // 0x1005e11c
}
