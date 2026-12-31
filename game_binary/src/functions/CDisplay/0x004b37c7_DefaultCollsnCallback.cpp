extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_

// 0x004b37c7 DefaultCollsnCallback
// Our code's name; no Mac or PPC name is tied to it. It is the collision callback GetCeilingHeight 0x004b3b8a, GenericSphereColl
// 0x004b3c45, MoveMissile 0x00503b12 and MovePlayer 0x00504765 pass: 0 when the hit object is the one in g_0x0063be88,
// otherwise 1. The file was named by its address.
int __cdecl DefaultCollsnCallback(int* hitObject)   // 0x004b37c7
{
    int r = 1;
    if (hitObject == (int*)g_0x0063be88) r = 0;
    return r;
}
