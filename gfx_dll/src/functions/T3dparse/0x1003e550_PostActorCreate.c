/* 0x1003e550 PostActorCreate: gives a new actor its action and, when it is to be active, its place among the active AIs; returns 1 when
   its definition has no such action. The third parameter, the tag, is not used; the parser also passes a sixth, for the name after SOUND,
   which this function does not take (and which is not that name: rule 297 of _t3dParseTokenStream 0x100371e0). */
#include "T3dparse.h"
#include "Actor.h"

int __cdecl t3dSetActorCurrentAction(T3D_ACTORINSTANCE* actor, unsigned int action);       /* 0x1000d320 */

int __cdecl PostActorCreate(T3D_PARSECONTEXT* parser, T3D_ACTORINSTANCE* actor, char* unusedTag, int active, unsigned int action)   /* 0x1003e550 */
{
    T3D_WORLD* world = parser->world;

    if (t3dSetActorCurrentAction(actor, action)) {
        _t3dParseError(parser, "PostActorCreate: could not set actor current action");
        return 1;
    }
    if (active) {
        if (_t3dAppendItemToActiveAIList(world, (T3D_OBJECT*)actor) < 0) {
            _t3dParseError(parser, "PostActorCreate: could not append item to active AI list");
            return 1;
        }
    }
    return 0;
}
