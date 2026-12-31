/* 0x1003fb20 saveActorInstanceToEnvironment: one actor: its definition's tag, its own tag, whether its AI is active, its action, where it
   is, its two volumes and its user data, which its callback hands over. Gives 0, or -49858 for user data of more than 100 MB
   (t3dAllocateMemory 0x10081140 refuses that; without memory it ends the program). The DLL's own mistake: nothing checks that a tag
   fits into the 32 bytes for it; eqgame never calls the functions that lead here. The words behind the tokens are the text scanner's
   (_t3dScanAsciiGetToken 0x10030500). The name is ours. */
#include "worldcache.h"

typedef struct UserDataMessage {                /* what the actor's callback gets; our name (saveActorInstanceToEnvironment 0x1003fb20) */
    T3D_DATATYPE type;                          /* 0x42: how much user data there is; 0x43: hand it over */
    void* data;                                 /* where it goes */
    int size;                                   /* how much */
} UserDataMessage;

int __cdecl t3dGetActorDefinitionTag(T3D_ACTORDEFINITION* definition, char* tag);                  /* 0x1000a0a0 */
int __cdecl t3dGetActorTag(T3D_ACTORINSTANCE* actor, char* tag);                                   /* 0x1000a0a0 */
unsigned int __cdecl t3dGetActorDefinitionTagLength(T3D_ACTORDEFINITION* definition);              /* 0x100229c0 */
unsigned int __cdecl t3dGetActorTagLength(T3D_ACTORINSTANCE* actor);                               /* 0x100229c0 */
Volume* __cdecl t3dGetActorCollisionVolume(T3D_ACTORINSTANCE* actor);                              /* 0x10014bb0 */
int __cdecl t3dIsActorAIActive(T3D_ACTORINSTANCE* actor);                                          /* 0x1000dbe0 */
T3D_ACTORDEFINITION* __cdecl t3dGetActorDefinition(T3D_ACTORINSTANCE* actor);                      /* 0x1000dbb0 */
unsigned int __cdecl t3dGetActorCurrentAction(T3D_ACTORINSTANCE* actor);                           /* 0x1000d1b0 */
void* __cdecl t3dGetActorUserData(T3D_ACTORINSTANCE* actor);                                       /* 0x1000d1c0 */
int __cdecl t3dGetActorLocation(T3D_ACTORINSTANCE* actor, T3D_LOCATION* location);                 /* 0x1000d1d0 */
Volume* __cdecl t3dGetActorRenderVolume(T3D_ACTORINSTANCE* actor);                                 /* 0x1000d700 */
int __cdecl t3dSendMessageToActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_DATATYPE* message);     /* 0x1000cf20 */

int __cdecl saveActorInstanceToEnvironment(EnvironmentWriter* writer, T3D_ACTORINSTANCE* actor)   /* 0x1003fb20 */
{
    T3D_WORLD* world = writer->world;
    T3D_ACTORDEFINITION* definition;
    UserDataMessage message;
    T3D_LOCATION location;
    char tag[32];
    void* data;

    writeTokenToEnvironmentFile(writer, 0xAA);   /* ACTORINST */
    definition = t3dGetActorDefinition(actor);
    t3dGetActorDefinitionTag(definition, tag);
    writeTokenToEnvironmentFile(writer, 0x2D);   /* DEFINITION */
    writeStringToEnvironmentFile(writer, tag, t3dGetActorDefinitionTagLength(definition));
    t3dGetActorTag(actor, tag);
    if (tag[0]) {
        writeTokenToEnvironmentFile(writer, 0x5C);   /* TAG */
        writeStringToEnvironmentFile(writer, tag, t3dGetActorTagLength(actor));
    }
    if (t3dIsActorAIActive(actor))
        writeTokenToEnvironmentFile(writer, 0xA6);   /* ACTIVE */
    writeTokenToEnvironmentFile(writer, 0x2A);   /* CURRENTACTION */
    writeIntegerToEnvironmentFile(writer, t3dGetActorCurrentAction(actor) + 1);
    writeTokenToEnvironmentFile(writer, 0x37);   /* LOCATION */
    t3dGetActorLocation(actor, &location);
    location.regionNumber++;
    writeIntegerToEnvironmentFile(writer, location.regionNumber);
    writeFloatToEnvironmentFile(writer, location.position.x);
    writeFloatToEnvironmentFile(writer, location.position.y);
    writeFloatToEnvironmentFile(writer, location.position.z);
    writeIntegerToEnvironmentFile(writer, (int)location.heading);
    writeIntegerToEnvironmentFile(writer, (int)location.pitch);
    writeIntegerToEnvironmentFile(writer, (int)location.roll);
    writeVolumeDataToEnvironmentFile(writer, t3dGetActorCollisionVolume(actor));
    writeVolumeDataToEnvironmentFile(writer, t3dGetActorRenderVolume(actor));
    if (t3dGetActorUserData(actor)) {
        message.type = 0x42;
        message.data = NULL;
        message.size = 0x2000;
        t3dSendMessageToActor(world, actor, &message.type);
        if (message.size) {
            data = t3dAllocateMemory(message.size);
            if (!data)
                return -49858;
            message.type = 0x43;
            message.data = data;
            message.size = 0;
            t3dSendMessageToActor(world, actor, &message.type);
            if (message.size)
                writeUserDataToEnvironmentFile(writer, (char*)data, message.size);
            t3dFreeMemory(data);
        }
    }
    writeTokenToEnvironmentFile(writer, 0xBF);   /* ENDACTORINST */
    return 0;
}
