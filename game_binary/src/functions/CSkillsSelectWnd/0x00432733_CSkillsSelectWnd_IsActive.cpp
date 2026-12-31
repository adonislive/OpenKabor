// 0x00432733 CSkillsSelectWnd_IsActive (a member byte getter)
// Returns char on purpose (measured): with bool, as MMOBUGS's list has it (EQClasses.h:4013), the byte is
// converted and the build is not byte-identical.
#include "CSkillsSelectWnd.h"
char CSkillsSelectWnd::IsActive()   // 0x00432733
{ return Activated; }
