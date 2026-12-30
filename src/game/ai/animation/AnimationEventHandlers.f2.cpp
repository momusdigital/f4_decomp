// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/PLAYER_ACTION.h"

// @f4 0x140f6cc10  game/ai/animation/AnimationEventHandlers.cpp:2227
namespace ns_BowZoomStartHandler_executeHandler {
struct GlobalA
{
    uint8_t pad0[0x40];
    uint32_t m40;
    uint8_t pad44[0x40];
    float m84;
};

struct GlobalB
{
    uint8_t pad0[0x1A5];
    uint8_t m1A5;
};

struct ActorValueOwner
{
    virtual void vf0();
    virtual float GetValue(void* av) const;
};

struct Actor
{
    uint8_t pad0[0x58];
    ActorValueOwner mAVOwner;
};

struct AVHolder
{
    uint8_t pad0[0x68];
    void* m68;
};

struct TBO_InstanceData
{
    virtual void dtor(int flags);
    long uiRefCount;
};

struct EquipInst
{
    uint64_t m0;
    TBO_InstanceData* mRef;
    uint64_t m10;
};


struct BowZoomStartHandler
{
    virtual void vf0();
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

extern GlobalA* BSTSingletonSDMBase_pinstanceS_VATS;
extern uint8_t appTimer[];
extern GlobalB* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_2;

AVHolder* BSTSingletonImplicit_ActorValue_QInstance();
void BSTimer_SetGlobalTimeMultiplier(void*, float, uint32_t);
uint32_t* GetEquipIndexFromPayload(uint32_t*, Actor*, const BSFixedString*);
void Actor_GetCurrentWeapon(Actor*, EquipInst*, uint32_t);
void BGSEntryPoint_HandleEntryPoint(uint32_t, Actor*, EquipInst*, float*);
void Actor_HeavyBreath(Actor*, uint32_t, uint32_t);
void PlayerCharacter_AddPlayerAction(void*, uint32_t, uint32_t);

// src: PC_PDB_2019 0x140f6cc10
bool BowZoomStartHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    GlobalA* ga = BSTSingletonSDMBase_pinstanceS_VATS;
    if (ga->m40 == 0 && 0.0f == ga->m84)
    {
        AVHolder* avh = BSTSingletonImplicit_ActorValue_QInstance();
        float av = arActor.mAVOwner.GetValue(avh->m68);
        BSTimer_SetGlobalTimeMultiplier(appTimer, av, 0);

        float fbowZoom = 0.0f;
        uint32_t tmp;
        uint32_t* p = GetEquipIndexFromPayload(&tmp, &arActor, &arPayload);
        EquipInst inst;
        Actor_GetCurrentWeapon(&arActor, &inst, *p);
        BGSEntryPoint_HandleEntryPoint(0x14, &arActor, &inst, &fbowZoom);
        if (fbowZoom != 0.0f)
        {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->m1A5 = 1;
            Actor_HeavyBreath(&arActor, DST_MISC_BREATH_ENTER_BOW_ZOOM_SOUND, 0);
            if (&arActor == TESObjectREFR_pPlayerRefr)
            {
                PlayerCharacter_AddPlayerAction(pPlayer_2, PLAYER_ACTION_IRON_SIGHTS, 0);
            }
        }
        TBO_InstanceData* ref = inst.mRef;
        if (ref != 0)
        {
            if (_InterlockedExchangeAdd(&ref->uiRefCount, -1) - 1 == 0)
            {
                ref->dtor(1);
            }
        }
    }
    return true;
}
}   // namespace ns_BowZoomStartHandler_executeHandler

// @f4 0x140f6cd40  game/ai/animation/AnimationEventHandlers.cpp:2256
namespace ns_BowZoomStopHandler_executeHandler {
class Actor;

class BSFixedString;

class BowZoomStopHandler;

// src: reasoned layout from this function: the zoom state (an active count at +0x40, a value at +0x84)
struct BowZoomState {
    uint8_t unk00[0x40];
    uint32_t unk40;   // 40
    uint8_t unk44[0x40];
    float unk84;      // 84
};

// src: reasoned layout from this function: the player camera's flag at +0x1A5
struct BowZoomCamera {
    uint8_t unk000[0x1a5];
    bool unk1A5;      // 1A5
};

class PlayerCharacter;
extern BowZoomState* BSTSingletonSDMBase_pinstanceS_VATS;      // the zoom state
extern BowZoomCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // the player camera (modding community: PlayerCamera singleton)
extern PlayerCharacter* pPlayer_2;   // the player character (modding community: PlayerCharacter singleton)
extern uint8_t appTimer;            // the object the zoom value is set on
extern float real_3f800000;              // 1.0
void BSTimer_SetGlobalTimeMultiplier(void* object, float value, uint32_t flags);         // sets the zoom value
void Actor_HeavyBreath(Actor* actor, uint32_t value, uint32_t flags);      // an actor update (0x6B)
void PlayerCharacter_RemovePlayerAction(PlayerCharacter* player, uint32_t value, uint32_t flags);  // a player update (8)

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (BowZoomStopHandler). Resets the zoom value when no zoom is active, runs the actor update when the camera flag
// at +0x1A5 is set, clears it, updates the player and reports the event handled.
bool ExecuteHandler(BowZoomStopHandler* handler, Actor& arActor, const BSFixedString& tag)
{
    BowZoomState* state = BSTSingletonSDMBase_pinstanceS_VATS;
    if (!state->unk40 && state->unk84 == 0.0f) {
        BSTimer_SetGlobalTimeMultiplier(&appTimer, real_3f800000, 0);
    }
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->unk1A5) {
        Actor_HeavyBreath(&arActor, DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND, 0);
    }
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->unk1A5 = false;
    PlayerCharacter_RemovePlayerAction(pPlayer_2, PLAYER_ACTION_IRON_SIGHTS, 0);
    return true;
}
}   // namespace ns_BowZoomStopHandler_executeHandler
