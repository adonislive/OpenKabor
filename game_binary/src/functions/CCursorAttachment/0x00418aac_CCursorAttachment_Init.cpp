#include "CCursorAttachment.h"


// 0x00418aac CCursorAttachment_Init
// MMOBUGS's list's name only (EQClasses.h:1416, void Init(void)); ours: InitializeCursorAttachmentState. It sets
// AttachType and Index to -1. Callers: the constructor 0x00418840 and Deactivate 0x00419147.
void CCursorAttachment::Init()   // 0x00418aac
{ AttachType = -1; Index = -1; }
