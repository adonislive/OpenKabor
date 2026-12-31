
// 0x00521590 EQSwitch_ResetSwitchState (MMOBUGS EQClasses.h:5814, with no address there: taken by its name and argument; Mac and
// PPC have no name for it): the default position, heading and pitch, and State from its argument; our earlier name ResetSwitchPosition

#include "EQSwitch.h"
void EQSwitch::ResetSwitchState(unsigned char switchState)   // 0x00521590
{
    Y = DefaultY;
    X = DefaultX;
    Z = DefaultZ;
    Heading = DefaultHeading;
    Pitch = DefaultPitch;
    if (switchState == 1) {
        State = 2;
    } else {
        State = (State == 3) ? 0 : switchState;
    }
}
