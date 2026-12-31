
// 0x0054eae2 SoundManager::SetListenerLocation
// Sets x,y,z position and orientation angle, then forwards to AIL_set_3D_position + AIL_set_3D_orientation

extern "C" {
    __declspec(dllimport) void __stdcall AIL_set_3D_position(int, float, float, float);  // 0x005e33d4 IAT: AIL_set_3D_position
    __declspec(dllimport) void __stdcall AIL_set_3D_orientation(int, float, float, float, float, float, float);  // 0x005e33d8 IAT: AIL_set_3D_orientation
    double __cdecl sin(double);
    double __cdecl cos(double);
}

#include "SoundManager.h"
void SoundManager::SetListenerLocation(float x, float y, float z, float angle)   // 0x0054eae2
{
    ListenerX = x;
    ListenerY = y;
    ListenerZ = z;
    ListenerAngle = angle;
    if (Listener3D) {
        AIL_set_3D_position( // 0x005e33d4
            Listener3D, x, y, z);
        double a = angle;
        AIL_set_3D_orientation( // 0x005e33d8
            Listener3D,
            (float)cos(a), (float)sin(a),
            0.0f, 0.0f, 0.0f,
            (-1.0f));   // 0x005e7378
    }
}
