// 0x1007fe40 t3dDPVSUpdateActor: tells the visibility library (dpvs.dll) where an actor is, when it moved, turned or changed its size since the last
// time. For an actor that is tested as a sphere the turn doesn't count. The name is as in the Mac symbols.
// The (float) conversion of the heading emits no code, but without it the compiler puts the copy of the turn matrix one instruction later. One or two
// of the three angles must have it; which ones the DLL's source had can't be told from the bytes.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void __cdecl t3dDPVSUpdateActor(T3D_ACTORINSTANCE* actor)
{
    DPVSEntry* entry;
    int i, j;
    float scale;

    if (!g_bUseUmbra)
        return;
    entry = *(DPVSEntry**)&actor->tag;
    if (!entry)
        return;
    if (entry->sphereModel) {
        DPVS::Matrix4x4 matrix;
        D3DXVECTOR3 place;

        if (actor->location.position.x == entry->location.position.x && actor->location.position.y == entry->location.position.y
            && actor->location.position.z == entry->location.position.z
            && actor->scaleFactor == entry->scaleFactor)
            return;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                matrix.m[i][j] = (i != j) ? 0.0f : 1.0f;
        scale = actor->scaleFactor;
        D3DXMatrixScaling((D3DXMATRIX*)&matrix, scale, scale, scale);
        place = D3DXVECTOR3(actor->location.position.x, actor->location.position.y, actor->location.position.z);
        matrix.m[3][0] = place.x;
        matrix.m[3][1] = place.y;
        matrix.m[3][2] = place.z;
        entry->object->setObjectToCellMatrix(matrix);
        entry->location.position.x = actor->location.position.x;
        entry->location.position.y = actor->location.position.y;
        entry->location.position.z = actor->location.position.z;
        entry->scaleFactor = actor->scaleFactor;
    } else {
        DPVS::Matrix4x4 matrix, aroundX, aroundY, aroundZ, size, turn;
        float heading, pitch, roll;
        D3DXVECTOR3 place;

        if (actor->location.position.x == entry->location.position.x && actor->location.position.y == entry->location.position.y
            && actor->location.position.z == entry->location.position.z
            && actor->location.heading == entry->location.heading && actor->location.pitch == entry->location.pitch
            && actor->location.roll == entry->location.roll
            && actor->scaleFactor == entry->scaleFactor)
            return;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                matrix.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundX.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundY.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundZ.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                size.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                turn.m[i][j] = (i != j) ? 0.0f : 1.0f;
        heading = (float)(actor->location.heading * 0.703125f);      /* 360 / 512: in degrees */
        roll = actor->location.roll * 0.703125f;
        pitch = actor->location.pitch * 0.703125f;
        D3DXMatrixRotationY((D3DXMATRIX*)&aroundY, D3DXToRadian(-pitch));
        D3DXMatrixRotationX((D3DXMATRIX*)&aroundX, D3DXToRadian(roll));
        D3DXMatrixRotationZ((D3DXMATRIX*)&aroundZ, D3DXToRadian(heading));
        scale = actor->scaleFactor;
        D3DXMatrixScaling((D3DXMATRIX*)&size, scale, scale, scale);
        D3DXMatrixMultiply((D3DXMATRIX*)&turn, (D3DXMATRIX*)&turn, (D3DXMATRIX*)&aroundX);
        D3DXMatrixMultiply((D3DXMATRIX*)&turn, (D3DXMATRIX*)&turn, (D3DXMATRIX*)&aroundY);
        D3DXMatrixMultiply((D3DXMATRIX*)&turn, (D3DXMATRIX*)&turn, (D3DXMATRIX*)&aroundZ);
        D3DXMatrixMultiply((D3DXMATRIX*)&turn, (D3DXMATRIX*)&turn, (D3DXMATRIX*)&size);
        matrix = turn;
        place = D3DXVECTOR3(actor->location.position.x, actor->location.position.y, actor->location.position.z);
        matrix.m[3][0] = place.x;
        matrix.m[3][1] = place.y;
        matrix.m[3][2] = place.z;
        entry->object->setObjectToCellMatrix(matrix);
        entry->location.position.x = actor->location.position.x;
        entry->location.position.y = actor->location.position.y;
        entry->location.position.z = actor->location.position.z;
        entry->location.heading = actor->location.heading;
        entry->location.pitch = actor->location.pitch;
        entry->location.roll = actor->location.roll;
        entry->scaleFactor = actor->scaleFactor;
    }
}
