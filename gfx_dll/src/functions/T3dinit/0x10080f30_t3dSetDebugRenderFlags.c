/* 0x10080f30 t3dSetDebugRenderFlags: sets the flags for debugging the drawing and gives them; 1 only asks for them, 2 clears them. Nothing in
   the DLL reads them, so they change nothing. */
extern int debugRenderFlags;   /* 0x10a4fa7c */

int t3dSetDebugRenderFlags(int flags)
{
    if (flags != 1 && debugRenderFlags != flags)   /* 0x10a4fa7c */
        debugRenderFlags = flags != 2 ? flags : 0;   /* 0x10a4fa7c */
    return debugRenderFlags;   /* 0x10a4fa7c */
}
