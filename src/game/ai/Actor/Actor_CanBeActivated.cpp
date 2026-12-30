#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include "NiPointer.h"
#include "AIProcess.h"

// src: PC_PDB_2019 0x140d96070 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectCELL;

// src: PDB 1.10.155 (enumeration)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// src: PDB 1.10.155 (enumeration)
enum SCENE_ACTOR_FLAG
{
    SAF_NOPLAYERACTIVATION = 0,
    SAF_OPTIONAL = 1,
    SAF_RUN_ONLY_SCENE_PACKAGES = 2,
    SAF_NOCOMMANDSTATE = 3,
    SAF_COUNT = 4
};


// src: PDB 1.10.155 (base; the flags word at +0x70 that the code tests)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x50];
    unsigned int unknown070;  // 70
    uint8_t unknown074[0x4];
};


class BGSScene;

// src: PDB 1.10.155 (bases, members, virtual slots 74 to 92; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual bool IsTalking() const;
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual BGSScene* GetCurrentScene() const;

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (base, members, ComputeSceneActorFlagValue with its parameters, the player dialogue scene test;
// the size, 0xE8)
class BGSScene : public TESForm
{
public:
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const;
    // BGSScene::QPlayerDialogueScene (src: PDB 1.10.155): the shared map has no name at this address.
    bool BGSScene_QPlayerDialogueScene() const;
    bool QPlayerDialogueScene() const
    {
        if (pTemplateScene)
            return pTemplateScene->BGSScene_QPlayerDialogueScene();
        return (uiFlags >> 5) & 1;
    }

    uint8_t unknown020[0x90];
    BGSScene* pTemplateScene;  // b0
    unsigned int uiFlags;      // b8
    uint8_t unknown0bc[0x2c];
};

// src: PDB 1.10.155 (bases, members; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool CanBeActivated() const;

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x134];
    unsigned int uiFlags;      // 43c
    unsigned int uiMoreFlags;  // 440
    uint8_t unknown444[0x4c];
};

class PlayerCharacter : public Actor
{
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// a .data global with no name in the shared map: the HUD message string pointer
extern const char* sSceneBlockingActorActivation_uValue_str;

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apMessage, const char* apSubMessage, bool abShowSubtitle, bool abCanBeQueued);
}

static inline bool HasFlag(unsigned int flags, unsigned int bit)
{
    return (flags >> bit) & 1;
}

bool Actor::CanBeActivated() const
{
    bool allowed = true;
    BGSScene* pScene = GetCurrentScene();

    if (nLifeState == ACTOR_LIFE_STATE_DYING
        || HasFlag(data.pObjectReference->unknown070, 23)
        || HasFlag(uiFlags, 31)
        || HasFlag(iFormFlags, 23)
        || (!HasFlag(uiFlags, 1) && pPlayer_2->IsTalking())
        || ((uiMoreFlags & 1) && IsTalking()))
    {
        allowed = false;
    }
    else if (pScene && (pScene->ComputeSceneActorFlagValue(
        cFormType == 0x41 ? this : 0, SAF_NOPLAYERACTIVATION)
        || pScene->QPlayerDialogueScene()))
    {
        if (!pScene->QPlayerDialogueScene())
            SendHUDMessage::ShowHUDMessage(sSceneBlockingActorActivation_uValue_str, 0, true, true);
        allowed = false;
    }

    return allowed;
}
