// 0x005203e6 EQPlayer_GetBaseFaceNbr
#include "EQPlayer.h"
unsigned char EQPlayer::GetBaseFaceNbr(int faceId, unsigned char *outFaceGroup)   // 0x005203e6
{
    if (faceId < 0)
        faceId = Face;
    if (faceId < 10) {
        if (outFaceGroup)
            *outFaceGroup &= 0;
        return (unsigned char)faceId;
    }
    char remainder = (char)(faceId % 10);
    if (outFaceGroup) {
        *outFaceGroup = (unsigned char)((faceId - (unsigned char)remainder) / 10);
    }
    return remainder;
}
