// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSSoundHandle.h"
#include "BSReadWriteLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "ActorState.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "BSFixedString.h"
#include "hknpCollisionTypes.h"
#include "BSTSingletonImplicit.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/NiTFlags.h"
#include "AIProcess.h"
#include "NiAVObject.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BGSLoadFormData.h"
#include "types/BGSKeyword.h"
#include "types/Calendar.h"
#include "types/BGSLocation.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/TESObjectCELL.h"
#include "types/bhkNPCollisionObject.h"
#include "types/DialogueResponse.h"
#include "types/TESTopic.h"
#include "types/BGSAction.h"
#include "types/BGSAnimationSequencer.h"
#include "shared/BGSDefaultObjectManager.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/PACKAGE_DATA.h"
#include "types/TESPackage.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x140d72ae0  game/ai/Actor.cpp:17934
namespace ns_Actor_IsOnMovingObject {
class bhkCharacterController;
class bhkNPCollisionObject;
class TESObjectREFR;


// The engine's physics world, as far as this function calls it (its read/write marks are not in the map).
class hknpBSWorld
{
public:
    void markForRead();   // marks the world for reading
    void unmarkForRead();   // unmarks a read
    void unmarkForWrite();   // unmarks a write
};

// Set on a thread that already holds the physics world (no read mark needed).  src: reasoned name (thread-local bool)
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Holds the physics world for reading for its scope (unless the thread already holds it).  src: reasoned name; the
// constructor and destructor are the game's inlined code
class bhkWorldReadScope
{
public:
    explicit bhkWorldReadScope(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->markForRead();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldReadScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    hknpBSWorld* GetWorld() const;   // AccessWorld
    bool IsBodyKeyframed() const;
    bool IsAddedToWorld() const;
    bool GetPreviousLinearVelocity(hkVector4f& arVelocity) const;
    hknpBodyId GetBodyId() const;
};

// src: PC_PDB_2019 (bhkCharacterController)
class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}


class TESBoundObject : public TESForm
{
};

// Only the members this function reads (TESObjectREFR.h is flag-only): the base object at 0xe0 (data.pObjectReference)
class TESObjectREFR
{
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    char pad000[0xe0];
    TESBoundObject* pObjectReference;   // 0xe0
};

// Speed scale and the minimum squared speed of a moving support.  src: reasoned names (float constants)
extern const float fHk2BSScaleSC_Actor;
extern const float fMinMoveSpeedSqrS_Actor;

// Only the members this function reads (Actor.h is flag-only).
class Actor
{
public:
    bool IsOnMovingObject(bool aCheckMinimumSpeed) const;

    char pad000[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 0x140d72ae0
bool Actor::IsOnMovingObject(bool aCheckMinimumSpeed) const
{
    hkVector4f supportBodyPrevVel;
    supportBodyPrevVel.setZero();
    bhkCharacterController* pController = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    bhkNPCollisionObject* pSupportBody = pController ? pController->GetSupportBody() : 0;
    bool bOnMovingObject = false;
    if (pSupportBody)
    {
        hknpBSWorld* pWorld = pSupportBody->GetWorld();
        bhkWorldReadScope kReadScope(pWorld);
        const bool bKeyframed = pSupportBody->IsBodyKeyframed();
        if (pWorld && pSupportBody->IsAddedToWorld() && bKeyframed && pSupportBody->GetPreviousLinearVelocity(supportBodyPrevVel))
        {
            TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld, pSupportBody->GetBodyId());
            TESBoundObject* pBase = pRef ? pRef->GetObjectReference() : 0;
            // activators (0x1b) and statics, static collections and movable statics (0x24-0x26) count only when they
            // carry form flag 0x800; anything else under the actor is moving
            if (pBase && (pBase->cFormType == 0x1b || static_cast<unsigned char>(pBase->cFormType - 0x24) <= 2))
                bOnMovingObject = (pBase->iFormFlags & 0x800) > 0;
            else
                bOnMovingObject = true;
        }
    }
    return bOnMovingObject && (!aCheckMinimumSpeed || supportBodyPrevVel.lengthSquared<3>().getReal() * fHk2BSScaleSC_Actor * fHk2BSScaleSC_Actor > fMinMoveSpeedSqrS_Actor);
}
}   // namespace ns_Actor_IsOnMovingObject

// @f4 0x140d72f20  game/ai/Actor.cpp:31292
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS10")
#pragma push_macro("SLOTS2")
#pragma push_macro("SLOTS4")
#pragma push_macro("SLOTS8")
namespace ns_Actor_SetCurrentScene {
class Actor;
class ActorValueInfo;
class AIProcess;
class BGSScene;
class TESObjectREFR;
class TESPackage;

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" __declspec(thread) bool TESDataHandler_bSaveLoad;

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return (flags >> 1) & 1; }

private:
    char saveLoadData[0x360];
    uint32_t flags;
};

extern "C" float Calendar_GetHour(const Calendar* calendar); // Elapsed game time in days.
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" BGSSaveLoadGame* pSaveLoadGame;
extern "C" Actor* TESObjectREFR_pPlayerRefr;

class ExtraDataList {
public:
    void SetSceneExtra(BGSScene* scene);
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    char otherActorValues[0x278];
    ActorValueInfo* packageEvaluationBlock;
};



template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    const unsigned int& EncodedValue() const { return handle.value; }

private:
    UntypedHandle handle;
};

#define SLOT(n) virtual void ReservedVirtual##n();
#define SLOTS2(n) SLOT(n##0) SLOT(n##1)
#define SLOTS4(n) SLOTS2(n) SLOT(n##2) SLOT(n##3)
#define SLOTS8(n) SLOTS4(n) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
#define SLOTS10(n) SLOTS8(n) SLOT(n##8) SLOT(n##9)

class TESForm {
public:
    virtual ~TESForm();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12)
    virtual bool AddChange(int change);

    void SetHasSpokenFlag(bool spoken);

private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOTS10(2) SLOTS10(3) SLOTS10(4) SLOTS10(5) SLOTS10(6) SLOTS10(7) SLOTS10(8)
    SLOTS2(9)
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* scene);
    SLOT(94) SLOT(95) SLOT(96) SLOT(97) SLOT(98) SLOT(99)
    SLOTS10(10) SLOTS10(11) SLOTS10(12) SLOTS10(13) SLOTS10(14) SLOTS10(15)
    SLOTS10(16) SLOTS10(17) SLOTS10(18) SLOTS2(19)
    virtual bool IsDead(bool checkEssential) const;

    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    char referenceData[0x58 - 0x30];
    ActorValueOwner actorValueOwner;
    char extraListData[0x100 - 0x60];
    ExtraDataList* extraList;
    char remainingReferenceData[0x110 - 0x108];
};

struct SmartPtr {
    TESObjectREFR* pointer;
};

bool ResolveHandle(const unsigned int* handle, SmartPtr& result);

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle)
    {
        reference.pointer = nullptr;
        ResolveHandle(&handle.EncodedValue(), reference);
    }

    ~NiPointer()
    {
        if (reference.pointer)
            reference.pointer->DecRefCount();
    }

private:
    SmartPtr reference;
};

namespace TESObjectREFR_Events {
void SendActorForOnPCDialogueTarget(const NiPointer<TESObjectREFR>& target);
}

template <class T, class Owner>
class NiTFlags {
public:
    bool TestBit(unsigned int shift) const { return (flags >> shift) & 1; }
    bool TestMask(T mask) const { return (flags & mask) != 0; }

    void SetBit(bool enabled, T mask)
    {
        if (enabled)
            flags |= mask;
        else
            flags &= ~mask;
    }

    void SetBit(T mask) { flags |= mask; }

private:
    T flags;
};

enum SCENE_ACTOR_FLAG {
    kIgnoreOutsideActions = 1,
    kSceneActorFlag2 = 2,
    kSceneActorFlag3 = 3
};

enum ACTOR_ACTION_TYPE {
    kCombatAction = 1,
    kDialogueAction = 2,
    kPackageAction = 3
};

extern "C" bool BGSScene_QPlayerDialogueScene(const BGSScene* scene); // Inherited player-dialogue flag.

class BGSScene {
public:
    bool ComputeSceneActorFlagValue(const TESObjectREFR* actor, SCENE_ACTOR_FLAG flag) const;
    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE action, bool ending);

    bool IsActive() const { return m_uFlags.TestMask(1); }
    bool EndsPlayerDialogueOnExit() const { return m_uFlags.TestBit(5); }
    bool RetainsPackageOverride() const { return (uiFlags >> 4) & 1; }
    bool UsesPlayerDialogue() const
    {
        if (pTemplateScene)
            return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return (uiFlags >> 5) & 1;
    }

private:
    char formData[0x28];
    NiTFlags<uint32_t, BGSScene> m_uFlags;
    char sceneData[0xb0 - 0x2c];
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
};

extern "C" void TESPackage_SetScriptPackage(TESPackage* package, bool enabled); // Toggles the package's scene flag.
extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process); // Gets the effective package.

class TESPackage {
public:
    enum { kSceneInterruptPackage = 0x18 };

    uint8_t GetType() const { return type; }

private:
    char formData[0x24];
    uint8_t type;
};

class AIProcess {
public:
    enum { kHighProcess = 0, kNoProcess = -1 };

    void ClearDialogHeadTrackTarget(Actor* actor, bool immediate);
    void ClearScriptHeadTrackTarget(Actor* actor);
    void ClearDefaultHeadTrackTarget(Actor* actor);
    bool QBlockPackageEvalForCompanionCommand(Actor& actor);
    void SetLastTimeProcessed(float days, bool reset);
    void SetProcedureEvalTimer(float seconds);
    void SetTalkingtoPC(bool talking);

    TESPackage* GetCurrentPackage() const { return currentPackage; }
    int GetProcessLevel() const { return ucProcessLevel; }

private:
    char processData[0x20];
    TESPackage* currentPackage;
    char processTimers[0xdf - 0x28];
    uint8_t ucProcessLevel;
};

unsigned int* AIProcess_GetCurrentFurnitureHandle(void* process, unsigned int* handle);
extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

static inline bool HasOccupiedFurniture(AIProcess* process)
{
    unsigned int handle;
    const unsigned int* furniture = AIProcess_GetCurrentFurnitureHandle(process, &handle);
    const unsigned int invalidFurniture = BSUntypedPointerHandle_21_5_hNull;
    return *furniture != invalidFurniture;
}

class Actor : public TESObjectREFR {
public:
    SLOT(193) SLOT(194) SLOT(195) SLOT(196) SLOT(197) SLOT(198) SLOT(199)
    SLOTS10(20) SLOTS10(21) SLOTS2(22)
    virtual void SetSceneDialogue(bool enabled);
    SLOT(223) SLOT(224) SLOT(225) SLOT(226) SLOT(227) SLOT(228) SLOT(229)
    SLOTS10(23) SLOTS4(24) SLOT(244) SLOT(245)
    virtual void EndDialogue();
    SLOT(247) SLOT(248) SLOT(249) SLOTS4(25)
    virtual bool IsInCombat() const;

    virtual void SetCurrentScene(BGSScene* scene);
    void SetFaceToArchetypeExpression();
    bool IsIgnoringCombat() const;

protected:
    enum ActorFlag {
        kInScene = 1 << 3,
        kNeedsPackageEvaluation = 1 << 16,
        kNeedsImmediateEvaluation = 1 << 17
    };
    enum RuntimeFlag {
        kForcePackageUpdate = 1 << 0,
        kScenePackageOverride = 1 << 4
    };
    enum ScheduleFlag {
        kSceneDialogue = 1 << 3,
        kRunsScenePackage = 1 << 4,
        kSceneScheduleFlag2 = 1 << 9,
        kSceneScheduleFlag3 = 1 << 13
    };

    bool IsInScene() const { return m_uFlags.TestBit(3); }
    bool HasSceneDialogue() const { return (uiMoreFlags >> 3) & 1; }
    bool RunsScenePackage() const { return (uiMoreFlags >> 4) & 1; }
    int GetCurrentProcessLevel() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessLevel() : AIProcess::kNoProcess;
    }

    void RequestPackageEvaluation(bool immediate)
    {
        NiTFlags<uint32_t, Actor> flags = m_uFlags;
        flags.SetBit(immediate, kNeedsImmediateEvaluation);
        flags.SetBit(kNeedsPackageEvaluation);
        m_uFlags = flags;
    }

    char actorData[0x2d0 - 0x110];
    NiTFlags<uint32_t, Actor> m_uFlags;
    char actorState[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
    char processData[0x310 - 0x308];
    BGSKeyword* pSpeakingAnimArchType;
    char actorRuntimeData[0x43c - 0x318];
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
    char remainingActorData[0x490 - 0x444];
};

#undef SLOTS10
#undef SLOTS8
#undef SLOTS4
#undef SLOTS2
#undef SLOT

class PlayerCharacter : public Actor {
public:
    bool GetUnderAIControl();

    BGSScene* GetDialogueScene() const { return GetCurrentScene() ? GetCurrentScene() : dialogueScene; }

    char playerData[0xd70 - sizeof(Actor)];
    BGSScene* dialogueScene;
};

extern "C" PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140d72f20
void Actor::SetCurrentScene(BGSScene* apScene)
{
    AutoMemContext context(0x70);
    if (!pSaveLoadGame->IsLoading() && !TESDataHandler_bSaveLoad)
        uiFlags &= ~kForcePackageUpdate;

    if (!apScene) {
        if (pSpeakingAnimArchType) {
            SetFaceToArchetypeExpression();
            pSpeakingAnimArchType = nullptr;
        }

        BGSScene* previousScene = GetCurrentScene();
        if (this == TESObjectREFR_pPlayerRefr) {
            pPlayer_2->pCurrentProcess->ClearDialogHeadTrackTarget(pPlayer_2, false);
            if (previousScene == pPlayer_2->GetDialogueScene())
                pPlayer_2->dialogueScene = nullptr;
        }

        if (pCurrentProcess) {
            if (!RunsScenePackage()) {
                pCurrentProcess->ClearScriptHeadTrackTarget(this);
                pCurrentProcess->ClearDefaultHeadTrackTarget(this);
                if (!IsDead(true)) {
                    const ActorValueInfo& value = *BSTSingletonImplicit<ActorValue>::QInstance().packageEvaluationBlock;
                    if (!(actorValueOwner.GetActorValue(value) > 0.0f) &&
                        !(pCurrentProcess && pCurrentProcess->QBlockPackageEvalForCompanionCommand(*this)) &&
                        (this != TESObjectREFR_pPlayerRefr ||
                         (pPlayer_2->GetUnderAIControl() &&
                          (!pCurrentProcess || !HasOccupiedFurniture(pCurrentProcess))))) {
                        AIProcess* const& process = pCurrentProcess;
                        RequestPackageEvaluation(false);
                        if (process)
                            process->SetLastTimeProcessed(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - 1.0f, false);
                    }
                }
                pCurrentProcess->SetProcedureEvalTimer(0.0f);
            } else if (TESPackage* package = pCurrentProcess->GetCurrentPackage()) {
                TESPackage_SetScriptPackage(package, false);
            }
        }

        if (IsInScene() && GetCurrentScene()->EndsPlayerDialogueOnExit()) {
            EndDialogue();
        } else if (pCurrentProcess && IsInScene() && GetCurrentScene()->UsesPlayerDialogue()) {
            pCurrentProcess->SetTalkingtoPC(false);
            SetHasSpokenFlag(true);
        }
        SetSceneDialogue(false);
        uiMoreFlags &= ~(kSceneScheduleFlag2 | kSceneScheduleFlag3);
    } else {
        if (apScene->ComputeSceneActorFlagValue(this, kSceneActorFlag2))
            uiMoreFlags |= kSceneScheduleFlag2;
        if (apScene->ComputeSceneActorFlagValue(this, kSceneActorFlag3))
            uiMoreFlags |= kSceneScheduleFlag3;

        if (apScene->UsesPlayerDialogue()) {
            SetSceneDialogue(true);
            TESObjectREFR_Events::SendActorForOnPCDialogueTarget(NiPointer<TESObjectREFR>(GetHandle()));
        }

        if (IsInCombat() && !IsIgnoringCombat() && GetCurrentProcessLevel() == AIProcess::kHighProcess &&
            !apScene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions)) {
            apScene->EvaluateOutsideActorAction(this, kCombatAction, false);
        } else if (HasSceneDialogue() && !apScene->UsesPlayerDialogue() &&
                   !apScene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions)) {
            apScene->EvaluateOutsideActorAction(this, kDialogueAction, false);
        } else if (pCurrentProcess) {
            const TESPackage* package = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
            if (package && package->GetType() == TESPackage::kSceneInterruptPackage &&
                !apScene->ComputeSceneActorFlagValue(this, kIgnoreOutsideActions))
                apScene->EvaluateOutsideActorAction(this, kPackageAction, false);
        }

        if (!apScene->IsActive())
            return;
        if (!apScene->RetainsPackageOverride())
            uiFlags &= ~kScenePackageOverride;
    }

    m_uFlags.SetBit(apScene != nullptr, kInScene);
    extraList->SetSceneExtra(apScene);
    const int kSceneChange = INT32_MIN;
    AddChange(kSceneChange);
}
}   // namespace ns_Actor_SetCurrentScene
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS10")
#pragma pop_macro("SLOTS2")
#pragma pop_macro("SLOTS4")
#pragma pop_macro("SLOTS8")

// @f4 0x140da7080  game/ai/Actor.cpp:24264
namespace ns_Actor_IsEscortingPlayer {
// Source: disassembly of 0x140da7080 + PC_PDB_2019 layouts of Actor, AIProcess, TESPackage, PACKAGE_DATA,
// NiPointer<TESObjectREFR>; shared headers TESObjectREFR.h, MagicTarget.h, ActorState.h and the others Actor.h includes

struct ActorCPMEvent;
class BSTransformDeltaEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}




// src: PC_PDB_2019 NiPointer<TESObjectREFR>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspOther) : m_pObject(aspOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }   // src: reasoned (compares the held pointer)
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 (map) BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 AIProcess (only the members used here)
class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();   // src: PC_PDB_2019 AIProcess::GetPackageThatIsRunning
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetTarget();   // src: PC_PDB_2019 AIProcess::GetIdleTarget
    bool IsEscortingPlayer();   // src: PC_PDB_2019 (map) AIProcess::IsEscortingPlayer
};

extern TESObjectREFR* pPlayer_2;   // src: reasoned (the player reference, compared against the escort target)

// src: reasoned (the player reference)
inline TESObjectREFR* GetPlayerRef()
{
    return pPlayer_2;
}

// Private copy of Actor (Actor.h is flag-only under Q5): its bases and its members up to pCurrentProcess.
// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool IsEscortingPlayer();

    NiTFlags<unsigned int,Actor> m_uFlags;   // 0x2d0
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

// src: reasoned (resolves a reference handle into a counted pointer)
inline NiPointer<TESObjectREFR> GetHandleRef(const BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x140da7080
bool Actor::IsEscortingPlayer()
{
    if (pCurrentProcess) {
        TESPackage* pPackage = pCurrentProcess->GetPackageThatIsRunning();
        // package type 2: escort
        if (pPackage && pPackage->PackData.cPackType == 2
            && GetHandleRef(pCurrentProcess->GetTarget()) == GetPlayerRef()) {
            return true;
        }
        if (pCurrentProcess) {
            return pCurrentProcess->IsEscortingPlayer();
        }
    }
    return false;
}
}   // namespace ns_Actor_IsEscortingPlayer

// @f4 0x140da7720  game/ai/Actor.cpp:24592
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_Actor_GetVATSAreaFree {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(const NiPoint3A &p) { _mm_store_ps(&x, p.get()); }
  NiPoint3A(__m128 p) { _mm_store_ps(&x, p); }
  __m128 get() const { return _mm_load_ps(&x); }
  NiPoint3A operator*(float scale) const {
    return _mm_mul_ps(_mm_set_ps1(scale), get());
  }
};

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void addHit(const hknpCollisionResult &);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

class hknpBSWorld : public hkReferencedObject {};

class CFilter;
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;

  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &) throw();
  void SetCollector(hknpCollisionQueryCollector *apCollector) {
    pnpCollector = apCollector;
    eCollectorType = 0;
  }
};

class CFilter {
public:
  CFilter(unsigned info) : uiFilter(info) {}
  CFilter() : uiFilter(0) {}
  unsigned short GetSystemGroup() const {
    return static_cast<unsigned short>(uiFilter >> 16);
  }
  unsigned uiFilter;
};

class bhkNPCollisionObject {
public:
  CFilter GetCollisionFilterInfo() const throw();
};

class Actor;
class TESObjectREFR;
class bhkWorld;

extern void CalcCameraShotDirection(NiPoint3A &arDirection, Actor *apFrom,
                          TESObjectREFR *apTarget, float afModAngleRad) throw();
extern bhkNPCollisionObject *AIProcess_GetCharController(AIProcess *self) throw();
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();
extern bool bhkWorld_PickObject(bhkWorld *self, bhkPickData &arPickData) throw();
extern NiAVObject *
bhkPickData_GetNiAVObject_hknpRayCastQueryResult(bhkPickData const *self,
              hknpRayCastQueryResult const &arResult) throw();
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *apAVObjectIn) throw();
extern bool bhkPickData_IsHitTriggerVolume(bhkPickData const *self,
                          hknpRayCastQueryResult const &arResult) throw();
extern float bhkPickData_GetHitFraction_hknpRayCastQueryResult(bhkPickData const *self,
                           hknpRayCastQueryResult const &arResult) throw();

extern TESObjectREFR *pPlayer_2;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    long count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

struct ReferenceVTable {
  void *methods0[0x3d8 / 8];
  NiPoint3 *(*GetLookingAtLocation)(const Actor *, NiPoint3 *);
};

class TESForm {
public:
  ReferenceVTable *vtable;
  char formState[0x12];
  unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handle;
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
};

template <class T> struct NiPointer {
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->handle.IncRef();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->handle.DecRef();
  }
};

class Actor : public TESObjectREFR {
public:
  char rotationAndData[0xd0 - 0xc0];
  NiPoint3 location;
  char extraState[0xf0 - 0xdc];
  struct LoadedData {
    char prefix[0x20];
    unsigned short flags;
  } *loadedData;
  char actorState[0x300 - 0xf8];
  AIProcess *pCurrentProcess;

  float GetVATSAreaFree(TESObjectREFR *apTarget, float afAngle);

  bool HasLoadedFlag(unsigned flag) const {
    if (!loadedData)
      return false;
    return (loadedData->flags & flag) != 0;
  }
  __forceinline unsigned int GetCollisionGroup() const {
    if (HasLoadedFlag(1)) {
      bhkNPCollisionObject *controller =
          pCurrentProcess ? AIProcess_GetCharController(pCurrentProcess) : 0;
      return (controller ? controller->GetCollisionFilterInfo() : CFilter())
          .GetSystemGroup();
    }
    return 6;
  }
};

struct VATS {
  char state[0x40];
  unsigned mode;
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern float fVATSSmartCameraCheckHeightOffset_uValue_str, fVATSSmartCameraCheckHeightMin_uValue_str, fDialogueSmartCameraCheckHeightOffset_uValue_str;
extern const float real_461c4000;
extern unsigned __int64 GetVATSPickFilter() throw();

// src: PC_PDB_2019 0x140da7720
float Actor::GetVATSAreaFree(TESObjectREFR *apTarget, float afAngle) {
  NiPoint3 fromPos;
  vtable->GetLookingAtLocation(this, &fromPos);
  if (BSTSingletonSDMBase_pinstanceS_VATS->mode) {
    float minimum = location.z + fVATSSmartCameraCheckHeightMin_uValue_str;
    float raised = fromPos.z + fVATSSmartCameraCheckHeightOffset_uValue_str;
    fromPos.z = raised > minimum ? raised : minimum;
  } else
    fromPos.z += fDialogueSmartCameraCheckHeightOffset_uValue_str;
  NiPoint3A direction;
  CalcCameraShotDirection(direction, this, apTarget, afAngle);
  NiPoint3A delta = direction * 10000.0f;
  NiPoint3 toPos;
  toPos = fromPos + delta;
  float maxDistance = real_461c4000;
  float distance = maxDistance;
  bool blocked = false;
  bhkPickData pd(CFilter(GetCollisionGroup() << 16), fromPos, toPos);
  pd.npCastQuery.m_flags |= 4;
  hknpAllHitsCollector collector;
  pd.SetCollector(&collector);
  pd.CustomCollideLayers = GetVATSPickFilter();
  TESObjectCELL *cell = pPlayer_2->pParentCell;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(cell);
  bhkWorld_PickObject(world, pd);
  for (int i = 0; !blocked && i < collector.m_hits.getSize(); ++i) {
    const hknpRayCastQueryResult &hit =
        static_cast<const hknpRayCastQueryResult &>(collector.m_hits[i]);
    NiAVObject *object = bhkPickData_GetNiAVObject_hknpRayCastQueryResult(&pd, hit);
    NiPointer<TESObjectREFR> ref(TESObjectREFR_FindReferenceFor3D(object));
    if (object && !bhkPickData_IsHitTriggerVolume(&pd, hit) && ref.m_pObject != this) {
      blocked = true;
      distance = bhkPickData_GetHitFraction_hknpRayCastQueryResult(&pd, hit) * maxDistance;
    }
  }
  return distance;
}
}   // namespace ns_Actor_GetVATSAreaFree
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140da8870  game/ai/Actor.cpp:20219
namespace ns_Actor_DoDeathStuff {
class Actor;
class BGSKeyword;
class TESActorBaseData;
class TESObjectREFR;
class TESTopicInfo;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void *aHandle, void *spSmartPointerOut);
extern void Actor_MurderAlarm(Actor *self, class TESObjectREFR *apRef);
extern void TESActorBaseData_SetPCFactionFlags(TESActorBaseData *self, int aeflag);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void *aHandle, void *spSmartPointerOut);

extern class BGSKeyword const *InteractionUtils_GetStayInFurnitureOnDeathKeyword();
extern void AIProcess_SetSitSleepState(AIProcess *self, class Actor *apActor, int aeState);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern void AIProcess_ClearRunOncePackage(AIProcess *self, class Actor &arActor);
extern void AIProcess_ClearCurrentPackage(AIProcess *self, class Actor &arActor);
extern void AIProcess_ClearQueueofGreetings(AIProcess *self);

extern void AIProcess_SetGreetingTimer(AIProcess *, float);
extern void Actor_SetPlayerTeammate(Actor *, bool, bool, bool);
extern bool bEssentialTakeNoDamage_uValue_str;
extern unsigned hPlayer_2;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void Release() {
    unsigned n = _InterlockedDecrement(&m_uiRefCount);
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
struct Handle {
  unsigned value;
  ~Handle() {}
};
struct KeywordInterface {
  virtual ~KeywordInterface();
  virtual bool HasKeyword(BGSKeyword const *, void *);
};
class TESObjectREFR {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void VSlot130();
  virtual void VSlot131();
  virtual void VSlot132();
  virtual void VSlot133();
  virtual void VSlot134();
  virtual void VSlot135();
  virtual void VSlot136();
  virtual void VSlot137();
  virtual void VSlot138();
  virtual void VSlot139();
  virtual void VSlot140();
  virtual void VSlot141();
  virtual void VSlot142();
  virtual void VSlot143();
  virtual void VSlot144();
  virtual void VSlot145();
  virtual void VSlot146();
  virtual void VSlot147();
  virtual void VSlot148();
  virtual void VSlot149();
  virtual void VSlot150();
  virtual void VSlot151();
  virtual void VSlot152();
  virtual void VSlot153();
  virtual void VSlot154();
  virtual void VSlot155();
  virtual void VSlot156();
  virtual void VSlot157();
  virtual void VSlot158();
  virtual void VSlot159();
  virtual void VSlot160();
  virtual void VSlot161();
  virtual void VSlot162();
  virtual void VSlot163();
  virtual void VSlot164();
  virtual void VSlot165();
  virtual void VSlot166();
  virtual void VSlot167();
  virtual void VSlot168();
  virtual void VSlot169();
  virtual void VSlot170();
  virtual void VSlot171();
  virtual void VSlot172();
  virtual void VSlot173();
  virtual void VSlot174();
  virtual void VSlot175();
  virtual void VSlot176();
  virtual void VSlot177();
  virtual void VSlot178();
  virtual void VSlot179();
  virtual void VSlot180();
  virtual void VSlot181();
  virtual void VSlot182();
  virtual void VSlot183();
  virtual void VSlot184();
  virtual void VSlot185();
  virtual void VSlot186();
  virtual void VSlot187();
  virtual void VSlot188();
  virtual void VSlot189();
  virtual void VSlot190();
  virtual void VSlot191();
  virtual void VSlot192();
  virtual void VSlot193();
  virtual void VSlot194();
  virtual void VSlot195();
  virtual void VSlot196();
  virtual void VSlot197();
  virtual void VSlot198();
  virtual void VSlot199();
  virtual void VSlot200();
  virtual void VSlot201();
  virtual void VSlot202();
  virtual void KillDying();
  virtual void VSlot204();
  virtual void VSlot205();
  virtual void VSlot206();
  virtual void VSlot207();
  virtual void VSlot208();
  virtual void VSlot209();
  virtual void VSlot210();
  virtual void VSlot211();
  virtual void VSlot212();
  virtual void VSlot213();
  virtual void VSlot214();
  virtual void VSlot215();
  virtual void VSlot216();
  virtual void VSlot217();
  virtual void VSlot218();
  virtual void VSlot219();
  virtual void VSlot220();
  virtual void VSlot221();
  virtual void VSlot222();
  virtual void VSlot223();
  virtual void VSlot224();
  virtual void VSlot225();
  virtual void VSlot226();
  virtual void VSlot227();
  virtual void VSlot228();
  virtual void VSlot229();
  virtual void VSlot230();
  virtual void VSlot231();
  virtual void VSlot232();
  virtual void VSlot233();
  virtual void VSlot234();
  virtual void VSlot235();
  virtual void VSlot236();
  virtual void VSlot237();
  virtual void VSlot238();
  virtual void VSlot239();
  virtual void VSlot240();
  virtual void VSlot241();
  virtual void VSlot242();
  virtual void VSlot243();
  virtual void VSlot244();
  virtual void VSlot245();
  virtual void VSlot246();
  virtual void VSlot247();
  virtual void VSlot248();
  virtual void VSlot249();
  virtual void VSlot250();
  virtual void VSlot251();
  virtual void VSlot252();
  virtual void VSlot253();
  virtual void VSlot254();
  virtual void VSlot255();
  virtual void StopCombat();
  virtual void VSlot257();
  virtual void VSlot258();
  virtual void VSlot259();
  virtual void VSlot260();
  virtual void SetLifeState(int);
  char form[0x18];
  NiRefObject handleRef;
  char referenceState[0x50 - 0x30];
  KeywordInterface keywords;
  Handle GetHandle();
};
struct ActorBase {
  char form[0x68];
  char actorData;
};
class CombatController;
class Actor : public TESObjectREFR {
  char referenceData[0xe0 - sizeof(TESObjectREFR)];
  ActorBase *actorBase;
  char actorState[0x2d0 - 0xe8];
  struct ActorFlags {
    unsigned bits;
    void Set(unsigned mask, bool on) {
      if (on)
        bits |= mask;
      else
        bits &= ~mask;
    }
    bool Test(unsigned mask) const { return (bits & mask) != 0; }
  } m_uFlags;
  char position[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x328 - 0x308];
  CombatController* pCombatController;
  char combatState[0x384 - 0x330];
  unsigned hMyKiller;
  char killerState[0x43c - 0x388];
  unsigned uiFlags;
  bool Flag2(unsigned bit) const { return (uiFlags & (1u << bit)) != 0; }
  bool GetFlag(unsigned bit) const { return m_uFlags.Test(1u << bit); }

public:
  void DoDeathStuff();
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(Handle const &handle) : ptr(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((void *)&handle, this);
  }
  ~NiPointer() {
    if (ptr)
      ptr->handleRef.Release();
  }
};
extern void TESObjectREFR_Events_SendDeath(NiPointer<TESObjectREFR> const &,
                          NiPointer<TESObjectREFR> const &);
// src: PC_PDB_2019 0x140da8870
void Actor::DoDeathStuff() {
  bool essential = bEssentialTakeNoDamage_uValue_str ? Flag2(18) : false;
  if (essential)
    return;
  if (GetFlag(23)) {
    SetLifeState(2);
    return;
  }
  m_uFlags.Set(1u << 23, true);
  KillDying();
  if (GetFlag(2)) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hMyKiller, &resolved);
    NiPointer<Actor> spkiller;
    spkiller.ptr = resolved;
    if (spkiller.ptr)
      Actor_MurderAlarm(this, spkiller.ptr);
  }
  if (hMyKiller == hPlayer_2 && GetFlag(2) && actorBase)
    TESActorBaseData_SetPCFactionFlags(reinterpret_cast<TESActorBaseData *>(&actorBase->actorData),
                  0);
  {
    Handle killer = {hMyKiller};
    TESObjectREFR_Events_SendDeath(NiPointer<TESObjectREFR>(GetHandle()),
                  NiPointer<TESObjectREFR>(killer));
  }
  SetLifeState(2);
  if (pCombatController)
    StopCombat();
  if (pCurrentProcess) {
    AIProcess_SetGreetingTimer(pCurrentProcess, FLT_MAX);
    BGSKeyword const *keyword = InteractionUtils_GetStayInFurnitureOnDeathKeyword();
    if (!keywords.HasKeyword(keyword, 0))
      AIProcess_SetSitSleepState(pCurrentProcess, this, SIT_SLEEP_NORMAL);
    Actor_EndInterruptPackage(this, false);
    AIProcess_ClearRunOncePackage(pCurrentProcess, *this);
    AIProcess_ClearCurrentPackage(pCurrentProcess, *this);
    AIProcess_ClearQueueofGreetings(pCurrentProcess);
  }
  Actor_SetPlayerTeammate(this, false, true, false);
}
}   // namespace ns_Actor_DoDeathStuff

// @f4 0x140da8ba0  game/ai/Actor.cpp:27843
namespace ns_Actor_SetRotation {
class hknpBSWorld;
class bhkCharacterController : public bhkNPCollisionObject {};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  struct Dispatch {
    void *preceding[90];
    bool (*allowsPitch)(Actor *);
  } *vtable;
  char referenceState[0x2f8];
  AIProcess *pCurrentProcess;
  char actorState[0x110];
  TESRace *pRace;
  void SetRotation(const NiPoint3 &);
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const hkVector4f xmm_000000003f8000000000000000000000, xmm_0000000000000000000000003f800000, xmm_00000000000000003f80000000000000,
    g_vectorfConstants_2_m128_f32_0;
extern class bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern class hknpBSWorld *bhkNPCollisionObject_GetWorld(bhkNPCollisionObject const *self);
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hkQuaternionf_setAxisAngle_float(hkQuaternionf *self, class hkVector4f const &axis,
                          float angle);
extern void bhkCharacterController_ApplyRotation(bhkCharacterController *self,
                          class hkQuaternionf const &arRotZ, bool abForceWarp);
extern bool bhkNPCollisionObject_SetAngularVelocity(bhkNPCollisionObject *self,
                          class hkVector4f const &arAngVel);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR *self, class NiPoint3 const &arPoint);
class WorldLock {
  hknpBSWorld *world;
  enum Mode { Read, Write, None } mode;

public:
  explicit WorldLock(hknpBSWorld *w) : world(w), mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
// src: PC_PDB_2019 0x140da8ba0
void Actor::SetRotation(const NiPoint3 &arRot) {
  if (pCurrentProcess) {
    bhkCharacterController *controller = AIProcess_GetCharController(pCurrentProcess);
    if (controller) {
      WorldLock lock(bhkNPCollisionObject_GetWorld(controller));
      hkQuaternionf yawRot, pitchRot, rollRot, rot;
      hkQuaternionf_setAxisAngle_float(&yawRot, hkVector4f(xmm_000000003f8000000000000000000000), arRot.z);
      hkQuaternionf_setAxisAngle_float(&pitchRot, hkVector4f(xmm_0000000000000000000000003f800000), arRot.x);
      hkQuaternionf_setAxisAngle_float(&rollRot, hkVector4f(xmm_00000000000000003f80000000000000), arRot.y);
      rot.setMul(yawRot, pitchRot);
      rot.mul(rollRot);
      bhkCharacterController_ApplyRotation(controller, rot, true);
      bhkNPCollisionObject_SetAngularVelocity(controller, g_vectorfConstants_2_m128_f32_0);
    }
  }
  NiPoint3 rotation(arRot);
  if (pRace) {
    if (this != TESObjectREFR_pPlayerRefr && !vtable->allowsPitch(this))
      rotation.x = 0;
    if (pRace->HasFlag(4))
      rotation.y = 0;
  }
  TESObjectREFR_SetAngleOnReference(this, rotation);
}
}   // namespace ns_Actor_SetRotation

// @f4 0x140da8ed0  game/ai/Actor.cpp:28382
#pragma push_macro("RESERVED_VIRTUALS_4")
#pragma push_macro("RESERVED_VIRTUALS_8")
namespace ns_Actor_StopCurrentDialogue {
class Actor;
class AIProcess;
class BGSScene;
class DialogueItem;
class ExtraDataList;
class TESObjectREFR;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct SmartPtr
{
    TESObjectREFR* pointer;
};

// Owns the single reference acquired by the handle resolver.
class ResolvedReference
{
public:
    explicit ResolvedReference(TESObjectREFR* reference) : pointer(reference) {}
    ResolvedReference(ResolvedReference&& other) : pointer(other.pointer) { other.pointer = nullptr; }
    ~ResolvedReference();

    TESObjectREFR* pointer;

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);
};

bool ResolveHandle(const unsigned int* handle, SmartPtr& result);

// The handle manager supplies the invalid value and owns the packed handle format.
template <unsigned int IndexBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    ResolvedReference get() const
    {
        SmartPtr result = {nullptr};
        ResolveHandle(&handle.value, result);
        return ResolvedReference(result.pointer);
    }

    uint32_t Value() const { return handle.value; }

    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

enum ACTOR_SOUND_HANDLE
{
    kDialogueSound = 0
};

enum TOPIC_INFO_RESULT_SCRIPT
{
    kEndResult = 1
};


extern "C" bool BSSoundHandle_IsValid(const BSSoundHandle* sound); // Sound handle validity.

class AIProcess
{
public:
    const BSSoundHandle& GetSoundHandle(ACTOR_SOUND_HANDLE slot) const;
    void StopSoundHandle(ACTOR_SOUND_HANDLE slot);
    void SetDoingSayTo(bool doingSayTo);
    void SetGreetingFlag(bool greeting);
    void ClearLipAnim(Actor* actor);
    DialogueItem* GetGreetingInfo();
    void ClearGreetingInfoData();
    void SetLastGreeted(ObjectRefHandle target);
    void ClearActionHeadTrackTarget(Actor* actor, bool clear);
    void CleanUpGreetingInfo();
    void ResetFaceData(Actor& actor, float transition);
};

extern "C" void AIProcess_SetPCapLineFailed(AIProcess* process, bool enabled);

class ExtraDataList
{
public:
    DialogueItem* GetExtraSayToTopicDialogueItem();
};

bool RemoveSayToTopicInfoExtraData(ExtraDataList* extra);

class TESTopicInfo
{
public:
    BGSScene* RunResult(TOPIC_INFO_RESULT_SCRIPT type, ObjectRefHandle speaker, bool immediate);

    unsigned char unmodeledTopicInfo[0x44];
    uint16_t endFlags;

    bool EndsScene() const { return ((endFlags >> 6) & 1) != 0; }
};

class DialogueItem
{
public:
    bool HasNextResponse() const;
    DialogueResponse* GetCurrentResponse() const;
    bool NextResponse();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT type, bool immediate);
    void RunStartSceneOnEndResult();

    unsigned char unmodeledResponses[0x18];
    TESTopicInfo* info;
    TESTopic* topic;
};

extern "C" BGSScene* TESTopic_GetSceneforTopic(TESTopic* topic); // Scene associated with the dialogue topic.

class BGSScene
{
public:
    enum { kDialogueFinished = 0x100000 };
    unsigned char unmodeledSceneData[0x28];
    uint32_t flags;
};

struct DialogueRuntimeState
{
    unsigned char unmodeledRuntimeData[0x360];
    uint32_t flags;

    bool SuppressesDialogueResults() const { return ((flags >> 1) & 1) != 0; }
};

extern DialogueRuntimeState* pSaveLoadGame;

class SubtitleManager
{
public:
    void HideSubtitle(TESObjectREFR* reference);
    void KillSubtitles();
};

class MenuTopicManager
{
public:
    void SetLastSpeaker(Actor* speaker);

    unsigned char unmodeledMenuData[0x18];
    ActorHandle lastSpeaker;
};

extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// These declarations preserve the primary vtable slots of the recovered methods.
#define RESERVED_VIRTUALS_4(group) virtual void Reserved##group##A(); virtual void Reserved##group##B(); virtual void Reserved##group##C(); virtual void Reserved##group##D()
#define RESERVED_VIRTUALS_8(group) RESERVED_VIRTUALS_4(group##First); RESERVED_VIRTUALS_4(group##Second)

class TESForm
{
public:
    virtual ~TESForm();
    RESERVED_VIRTUALS_8(Form01);
    RESERVED_VIRTUALS_8(Form09);
    RESERVED_VIRTUALS_8(Form17);
    RESERVED_VIRTUALS_8(Form25);
    RESERVED_VIRTUALS_8(Form33);
    RESERVED_VIRTUALS_8(Form41);
    RESERVED_VIRTUALS_8(Form49);
    RESERVED_VIRTUALS_8(Form57);
    RESERVED_VIRTUALS_8(Form65);
    virtual void ReservedForm73();

    enum FormType : uint8_t { kActorForm = 0x41 };
    unsigned char unmodeledFormData[0x12];
    FormType formType;
    unsigned char unmodeledFormTail[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool HasReferences() const { return (refCount & 0x3ff) != 0; }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    RESERVED_VIRTUALS_8(Reference74);
    RESERVED_VIRTUALS_8(Reference82);
    virtual void ReservedReference90();
    virtual void ReservedReference91();
    virtual BGSScene* GetScene();
    virtual void ReservedReference93();
    virtual void ReservedReference94();
    virtual void ReservedReference95();
    virtual void ReservedReference96();
    virtual void StopCurrentDialogue(bool killSubtitles);
    RESERVED_VIRTUALS_8(Reference98);
    RESERVED_VIRTUALS_8(Reference106);
    RESERVED_VIRTUALS_8(Reference114);
    RESERVED_VIRTUALS_8(Reference122);
    RESERVED_VIRTUALS_8(Reference130);
    virtual void ReservedReference138();
    virtual void ReservedReference139();
    virtual NiAVObject* Get3D() const;
    RESERVED_VIRTUALS_8(Reference141);
    RESERVED_VIRTUALS_8(Reference149);
    RESERVED_VIRTUALS_8(Reference157);
    RESERVED_VIRTUALS_8(Reference165);
    RESERVED_VIRTUALS_8(Reference173);
    RESERVED_VIRTUALS_8(Reference181);
    RESERVED_VIRTUALS_8(Reference189);
    virtual void ReservedReference197();

    Actor* AsActor();
    ObjectRefHandle GetHandle();
    void SetSceneDialogueActionsComplete();

    unsigned char unmodeledReferenceData[0xd0];
    ExtraDataList* extraList;
    unsigned char unmodeledReferenceTail[0x148];
};

extern "C" void TESObjectREFR_SetSayToTopic(TESObjectREFR* reference, TESTopic* topic); // Set the Say To topic.

class Actor : public TESObjectREFR
{
public:
    void StopCurrentDialogue(bool killSubtitles) override;
    RESERVED_VIRTUALS_8(Actor198);
    RESERVED_VIRTUALS_8(Actor206);
    RESERVED_VIRTUALS_8(Actor214);
    RESERVED_VIRTUALS_8(Actor222);
    RESERVED_VIRTUALS_8(Actor230);
    RESERVED_VIRTUALS_8(Actor238);
    RESERVED_VIRTUALS_8(Actor246);
    RESERVED_VIRTUALS_8(Actor254);
    RESERVED_VIRTUALS_8(Actor262);
    virtual void ReservedActor270();
    virtual void ReservedActor271();
    virtual void ReservedActor272();
    virtual void ReservedActor273();
    virtual void SetDialogueReady(bool ready);

    ActorHandle GetActorHandle()
    {
        if (!HasReferences())
            return ActorHandle();
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    ObjectRefHandle GetHeadingTarget();

    enum ActorFlags
    {
        kDialogueEnded = 0x180,
        kSayToEnded = 0x400
    };

    struct ActorFlagSet
    {
        uint32_t value;

        void Set(ActorFlags flag) { value |= flag; }
    };

    AIProcess* GetCurrentProcess() const { return currentProcess; }

    enum DialogueFlags
    {
        kActiveDialogue = 0x1,
        kPendingDialogue = 0x40
    };

    unsigned char unmodeledActorData[0x80];
    ActorFlagSet actorFlags;
    unsigned char unmodeledActorProcessData[0x2c];
    AIProcess* currentProcess;
    unsigned char unmodeledActorDialogueData[0x74];
    ObjectRefHandle dialogueTarget;
    unsigned char unmodeledActorDialogueTimers[0xc];
    float dialogueTime;
    float dialogueDelay;
    unsigned char unmodeledActorDialogueState[0xac];
    uint32_t dialogueFlags;

    bool IsMenuDialogue() const { return ((dialogueFlags >> 3) & 1) != 0; }
    bool SkipsEndResult() const { return ((dialogueFlags >> 1) & 1) != 0; }
};

#undef RESERVED_VIRTUALS_8
#undef RESERVED_VIRTUALS_4

class PlayerCharacter : public Actor
{
public:
    void ResetPlayerGreetFlag();
};

extern PlayerCharacter* pPlayer_2;
extern const float real_3f400000; // Face-morph reset transition.

inline Actor* TESObjectREFR::AsActor()
{
    return formType == kActorForm ? static_cast<Actor*>(this) : nullptr;
}

inline ResolvedReference::~ResolvedReference()
{
    if (pointer)
        pointer->DecRefCount();
}

// src: Actor primary vtable and shared symbol map
void Actor::StopCurrentDialogue(bool abForce)
{
    if (currentProcess)
    {
        const BSSoundHandle handle = currentProcess->GetSoundHandle(kDialogueSound);
        if (BSSoundHandle_IsValid(&handle) || !(dialogueTime <= 0.0f) || abForce)
        {
            TESTopicInfo* sayToInfo = nullptr;
            DialogueItem* sayTo = extraList->GetExtraSayToTopicDialogueItem();
            if (sayTo)
                sayToInfo = sayTo->info;
            TESObjectREFR_SetSayToTopic(this, nullptr);
            RemoveSayToTopicInfoExtraData(extraList);

            if (sayToInfo)
            {
                if (!pSaveLoadGame->SuppressesDialogueResults())
                    sayToInfo->RunResult(kEndResult, GetHandle(), false);
                actorFlags.Set(kSayToEnded);
                GetCurrentProcess()->SetDoingSayTo(false);

                if (GetScene() && !sayTo->HasNextResponse() && sayTo->info->EndsScene())
                {
                    TESTopic* topic = sayTo->topic;
                    if (GetScene() == TESTopic_GetSceneforTopic(topic))
                        GetScene()->flags |= BGSScene::kDialogueFinished;
                }
            }

            currentProcess->StopSoundHandle(kDialogueSound);
            currentProcess->SetGreetingFlag(false);
            currentProcess->ClearLipAnim(this);

            if (IsMenuDialogue())
            {
                BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
                DialogueItem* greeting = currentProcess->GetGreetingInfo();
                if (greeting && !pSaveLoadGame->SuppressesDialogueResults())
                {
                    if (!SkipsEndResult())
                        greeting->RunResult(kEndResult, false);
                    greeting->RunStartSceneOnEndResult();

                    TESTopicInfo* greetingInfo = greeting->info;
                    if (GetScene() && greetingInfo && !greeting->HasNextResponse() && greeting->info->EndsScene())
                    {
                        TESTopic* topic = greeting->topic;
                        if (GetScene() == TESTopic_GetSceneforTopic(topic))
                            GetScene()->flags |= BGSScene::kDialogueFinished;
                    }
                    greeting->NextResponse();
                    SetSceneDialogueActionsComplete();
                    currentProcess->ClearGreetingInfoData();
                }
                const uint32_t thisHandle = GetActorHandle().Value();
                if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->lastSpeaker.Value() == thisHandle)
                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetLastSpeaker(nullptr);
            }
            else
            {
                DialogueItem* greeting = currentProcess->GetGreetingInfo();
                if (greeting && !pSaveLoadGame->SuppressesDialogueResults())
                {
                    if (!SkipsEndResult())
                        greeting->RunResult(kEndResult, false);
                    greeting->RunStartSceneOnEndResult();
                    greeting->NextResponse();
                }
                if (!greeting || !greeting->GetCurrentResponse())
                {
                    SetSceneDialogueActionsComplete();
                    const ResolvedReference& headingTarget = GetHeadingTarget().get();
                    if (TESObjectREFR* headingReference = headingTarget.pointer)
                    {
                        Actor* other = headingReference->AsActor();
                        if (other && other->currentProcess && other != pPlayer_2)
                        {
                            other->currentProcess->SetLastGreeted(ObjectRefHandle());
                            other->currentProcess->ClearActionHeadTrackTarget(other, true);
                        }
                    }
                    currentProcess->ClearActionHeadTrackTarget(this, true);

                    // Resolve from a copy of the actor's stored handle.
                    const ObjectRefHandle target = dialogueTarget;
                    const ResolvedReference& lastGreeted = target.get();
                    TESObjectREFR* lastGreetedReference = lastGreeted.pointer;
                    if (lastGreetedReference == pPlayer_2)
                        pPlayer_2->ResetPlayerGreetFlag();
                    currentProcess->CleanUpGreetingInfo();
                    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->lastSpeaker == GetActorHandle())
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetLastSpeaker(nullptr);
                }

                if (abForce)
                    BSTSingletonSDMBase_pinstanceS_SubtitleManager->KillSubtitles();
                else
                    BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
            }

            if (Get3D())
                currentProcess->ResetFaceData(*this, real_3f400000);
        }
        currentProcess->ClearLipAnim(this);
        AIProcess_SetPCapLineFailed(currentProcess, false);
    }

    SetDialogueReady(true);
    actorFlags.Set(kDialogueEnded);
    dialogueFlags &= ~(kActiveDialogue | kPendingDialogue);
    dialogueTime = -1.0f;
    dialogueDelay = 0.0f;
}
}   // namespace ns_Actor_StopCurrentDialogue
#pragma pop_macro("RESERVED_VIRTUALS_4")
#pragma pop_macro("RESERVED_VIRTUALS_8")

// @f4 0x140dc40a0  game/ai/Actor.cpp:7771
namespace ns_Actor_SetAnimationGraphManagerImpl {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSIntrusiveRefCounted
{
public:
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class bhkWorld;

namespace RagdollSystemUtils
{
struct SetPhysicsWorldFunctor
{
    SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bUnknown08(false) {}
    bhkWorld* pWorld;   // name is a guess
    bool bUnknown08;    // meaning unknown
};
}

class BSAnimationGraphEvent;


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
public:
    virtual void UnknownVirtual10();   // placeholder, not used here
protected:
    virtual void ModifyInitialAnimationStateImpl(bool abUnknown);
public:
    virtual bool UnknownVirtual20(BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) const = 0;   // the slot GetAnimationGraphManager calls
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) = 0;
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) const
    {
        return UnknownVirtual20(arspAnimGraphMgr);
    }

    template <class F>
    void ForEachAnimationGraph(F& arFunctor)
    {
        BSTSmartPointer<BSAnimationGraphManager> spAnimGraphMgr;
        if (GetAnimationGraphManager(spAnimGraphMgr))
            spAnimGraphMgr->ForEachAnimationGraph(arFunctor);
    }
};


template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the local buffer of the small array
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

struct SubgraphHandle
{
    uint64_t uiValue;   // meaning unknown
};

class SimpleAnimationGraphManagerLoadingTask;

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;   // NiPointer in the original
};

// Destroyed by DestroyPagedQueue; the constructor points +08 at +00.
struct PagedQueue
{
    void* pHead;           // +00 guess
    void* pTailLink;       // +08 guess: the address of the last link, pHead while empty
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint32_t uiUnknown30;  // meaning unknown
};

// Extra data type 0xCE.
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    BSTArray<BSTSmallArray<SubgraphHandle, 2> > SubgraphsA;  // +30 guess: name
    PagedQueue QueueA;                              // +48 guess: name
    PagedQueue QueueB;                              // +80 guess: name
    PagedQueue QueueC;                              // +B8 guess: name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayA;             // +F0 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayB;             // +110 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayC;             // +130 guess: element type and name
    unsigned int uiUnknown150;                                // meaning unknown
    bool bUnknown154;                                         // meaning unknown (the destructor tests it)
    bool bUnknown155;                                         // meaning unknown (the destructor tests it)
    bool bUnknown156;                                         // set once the preload has finished; meaning guessed
};


class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;          // name is a guess
    BSExtraData** ppTail;        // name is a guess
    unsigned char* pPresenceBits;   // name is a guess
};



class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetByType(unsigned char type)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(ExtraRWLock);
        return ExtraData.GetExtraData(type);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class BGSSaveLoadChangesMap;

class BGSSaveLoadGame
{
public:
    // +0x0: TESFileCollection SavedFiles (not used here)
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    // +0x30: BGSSaveLoadFormIDMap WorldspaceFormIDMap (not used here)
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    // +0x90
    uint64_t uiUnknown90;   // meaning unknown
    // +0x98: BSTHashMap QueuedInitPackageLocationsActorMap (not used here)
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    // +0xC8: BSTArray QueuedMoveToEditorLocationArray (not used here)
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    // +0xE0: BGSSaveLoadReferencesMap ReferencesMap (not used here)
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    // +0x140
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    // +0x178: BSTHashMap ChangedFormIDMap (not used here)
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    // +0x1A8: BGSReconstructFormsInAllFilesMap ReconstructForms (not used here)
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    // +0x208
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    // +0x228: BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap (not used here)
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    // +0x288
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    // +0x2B8: BGSSaveLoadFormIDMap FormIDMap (not used here)
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    // +0x318
    uint64_t uiUnknown318;   // meaning unknown
    // +0x320: BGSSaveLoadHistory History (not used here)
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    BSTArray<BGSLoadFormData*> FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned int iGlobalFlags;
};

extern BGSSaveLoadGame* pSaveLoadGame;   // BGSSaveLoadGame singleton

class Actor;

class AIProcess
{
public:
    void ClearSubGraphs(const Actor& arActor, bool abUnknown);
    void SetPreloadedInitialSubgraphs(const Actor& arActor, ExtraAnimGraphPreload& arPreload);
    bool LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimGraphMgr);
    bool LoadInitialSubGraphs(const Actor& arActor, const BSAnimationGraphManager& arAnimGraphMgr);
    bool SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};


class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred


class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};



class TESObjectCELL;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
public:
    uint32_t m_uFlags;               // NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor layout");
static_assert(offsetof(BGSSaveLoadGame, iGlobalFlags) == 0x360, "BGSSaveLoadGame layout");
static_assert(offsetof(ExtraAnimGraphPreload, SubgraphsA) == 0x30 && offsetof(ExtraAnimGraphPreload, SmallArrayA) == 0xf0 && offsetof(ExtraAnimGraphPreload, bUnknown156) == 0x156, "ExtraAnimGraphPreload layout");

// src: PC_PDB_2019 0x140dc40a0
bool Actor::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr)
{
    if (!arspAnimGraphMgr.pPtr)
    {
        RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc(0);
        ForEachAnimationGraph(setWorldFunc);
    }

    if (pCurrentProcess)
    {
        pCurrentProcess->ClearSubGraphs(*this, false);
        if (arspAnimGraphMgr.pPtr)
        {
            ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(spExtraList->GetByType(0xce));
            if (pPreload && pPreload->bUnknown156)
                pCurrentProcess->SetPreloadedInitialSubgraphs(*this, *pPreload);
            else
            {
                bool bLoadingGame = pSaveLoadGame && (bool)((pSaveLoadGame->iGlobalFlags >> 1) & 1);
                if (bLoadingGame)
                    pCurrentProcess->LoadSubGraphsForLoadGame(*this, *arspAnimGraphMgr);
                else
                    pCurrentProcess->LoadInitialSubGraphs(*this, *arspAnimGraphMgr);
            }
        }
        return pCurrentProcess->SetAnimationGraphManager(arspAnimGraphMgr);
    }
    return false;
}
}   // namespace ns_Actor_SetAnimationGraphManagerImpl

// @f4 0x140dc49c0  game/ai/Actor.cpp:37058
namespace ns_Actor_PollDefaultArchetypeChange {
class Actor;
class AIProcess;
class TESIdleForm;
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle; // 0x00
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther.Handle) {}

    Handle Handle; // 0x00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData; // 0x00
};

enum ArchetypePendingChangeType : uint8_t
{
    ARCHETYPE_CHANGE_NONE = 0,
    ARCHETYPE_CHANGE_FLAVOR = 1,
    ARCHETYPE_CHANGE_FLAVOR_IMMEDIATE = 2, // name reasoned from the two action getters
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_IMPERATIVE = 0,
        ACTIONPRIORITY_QUEUE = 1,
        ACTIONPRIORITY_TRY = 2,
    };

    struct Data
    {
        Data() { fData = 0.0f; }

        union
        {
            float fData; // 0x00
            uint32_t uiData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                Data aData);

public:
    TESObjectREFR* pRef;       // 0x08
    TESObjectREFR* pTargetRef; // 0x10
    BGSAction* pAction;        // 0x18
    Data data;                 // 0x20
};

// Holds the members that are constructed before BGSActionData stores its vtable pointer; the game's code stores no
// vtable pointer for this level (class name reasoned).
class __declspec(novtable) BGSActionDataEvents : public ActionInput
{
public:
    BGSActionDataEvents(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction,
                        TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), iResult(0), pAnimObjIdle(0), pSequence(0),
          uiFlags(0)
    {
    }

    BSFixedString AnimEvent;       // 0x28
    BSFixedString TargetAnimEvent; // 0x30
    int32_t iResult;               // 0x38
    TESIdleForm* pAnimObjIdle;     // 0x40
    TESIdleForm* pSequence;        // 0x48
    uint32_t uiFlags;              // 0x50
};

class BGSActionData : public BGSActionDataEvents
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                  Data aData)
        : BGSActionDataEvents(aePriority, apRef, apAction, apTargetRef, aData), uiExtra(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint32_t uiExtra; // 0x58, not identified yet
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                  Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }
    virtual ~TESActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

namespace BGSAnimationSystemUtils
{
bool RunActionOnActor(Actor& arActor, TESActionData& arActionData, bool abDeferred);
}

BGSAction* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor(); // AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype(); // AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor (other variant)
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(); // AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState

class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager; // BGSSynchronizedAnimationManager::pinstanceS

class BGSSynchronizedAnimationManager
{
public:
    static BGSSynchronizedAnimationManager* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager; }
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};

extern BSFixedString ManualGraphChange;                    // ManualGraphChange

class AIProcess
{
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor& arActor) const;
    void ClearUnusedDefaultAnimationSet(const Actor& arActor);
    ArchetypePendingChangeType GetArchetypeChangeType() const;
    void SetArchetypeChangeType(const ArchetypePendingChangeType& aeType);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual bool GetGraphVariableBool(const BSFixedString& arVariable, bool& arOut) const; // slot 21
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08[8]; // not identified yet (TESForm members and the bases up to 0x48)
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder
{
public:
    ObjectRefHandle GetHandle();

    uint64_t unk50[27]; // not identified yet (up to MagicTarget)
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldBeRagdolled() const;
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)((uiStateFlags2 >> 1) & 7); }

    uint64_t unk128[1];         // not identified yet (ActorState vtable pointer)
    uint32_t uiStateFlags1;     // 0x130 (ActorState)
    uint32_t uiStateFlags2;     // 0x134 (ActorState: life state in bits 1-3, knock state in bits 18-19)
    uint64_t unk138[57];        // not identified yet
    AIProcess* pCurrentProcess; // 0x300

protected:
    void PollDefaultArchetypeChange(bool abForceChangeC);
};

// Once the default animation subgraph has loaded (or when forced), drops the unused default animation set and, for a
// living actor that is not ragdolled, in a synchronized scene or changing graphs manually, runs the pending
// archetype-change action; if that fails it reinitializes the graph to its base state. Clears the pending change.
// src: PC_PDB_2019 0x140dc49c0
void Actor::PollDefaultArchetypeChange(bool abForceChangeC)
{
    if (!pCurrentProcess)
        return;
    if (!pCurrentProcess->IsDefaultSubgraphFinishedLoading(*this) && !abForceChangeC)
        return;

    pCurrentProcess->ClearUnusedDefaultAnimationSet(*this);

    bool bmanualGraphChange = false;
    if (GetLifeState() < ACTOR_LIFE_STATE_UNCONSCIOUS && !(uiStateFlags2 & 0xC0000) && !ShouldBeRagdolled() &&
        !BGSSynchronizedAnimationManager::QInstance()->IsReferenceInSynchronizedScene(GetHandle()) &&
        !(GetGraphVariableBool(ManualGraphChange, bmanualGraphChange) && bmanualGraphChange))
    {
        ArchetypePendingChangeType eType = pCurrentProcess->GetArchetypeChangeType();
        if (eType != ARCHETYPE_CHANGE_NONE)
        {
            BGSAction* pAction = eType == ARCHETYPE_CHANGE_FLAVOR ? AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor() : AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype();
            bool bFailed;
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, pAction, 0, ActionInput::Data());
                bFailed = !BGSAnimationSystemUtils::RunActionOnActor(*this, actionData, true);
            }
            if (bFailed)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0,
                                         ActionInput::Data());
                actionData.DoIt();
            }
        }
    }

    pCurrentProcess->SetArchetypeChangeType(ARCHETYPE_CHANGE_NONE);
}
}   // namespace ns_Actor_PollDefaultArchetypeChange

// @f4 0x140dc4c10  game/ai/Actor.cpp:37087
namespace ns_Actor_PollItemEquip {
class Actor;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct ActorVirtuals {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
  void *actorMethods[20];
  bool (*ShouldHandleEquipNow)(const Actor *);
};
struct IAnimationGraphManagerHolder {
  struct Methods {
    void *graphMethods[21];
    bool (*GetGraphVariableImpl)(const IAnimationGraphManagerHolder *,
                                 const BSFixedString &, bool &);
  };
  Methods *methods;
};
class TESObjectREFR {
public:
  ActorVirtuals *methods;
  char referenceBases[0x40];
  IAnimationGraphManagerHolder graph;
  ObjectRefHandle GetHandle();
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(ObjectRefHandle) const;
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
static inline BGSSynchronizedAnimationManager *QSyncManager() {
  return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
}
extern BSFixedString ManualGraphChange;
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class ActionQueue;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) throw() : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() throw() {}
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() throw() {}
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target,
                Data data = 0.0f) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class AIProcess;
class Actor : public TESObjectREFR {
public:
  char components[0x134 - sizeof(TESObjectREFR)];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool ShouldBeRagdolled() const;

protected:
  void PollDefaultArchetypeChange(bool);
  void PollItemEquip(bool abForceEquipC);
};
enum ArchetypePendingChangeType : char { NoPendingChange };
enum WEAPON_CULL_TYPE { AllWeaponBones };
class AIProcess {
public:
  bool IsWeaponSubgraphFinishedLoading(const Actor &) const;
  void ClearUnusedWeaponAnimationSet(const Actor &);
  void ClearItemEquipQueued();
  void SetProcessingForceEquip(bool);
  bool HasDefaultAnimationSet() const;
  bool SetWeaponBonesCulled(const Actor &, bool, WEAPON_CULL_TYPE);
  void SetArchetypeChangeType(const ArchetypePendingChangeType &);
  bool QueueItemEquip();
};
extern bool AIProcess_CurrentlyLoadingWeaponSet(AIProcess const *);
extern bool AIProcess_QAllowForceReadyWeapon(AIProcess const *);
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
namespace ActorUtils {
bool InCanUseForCombatFurniture(const Actor &);
}
// src: PC_PDB_2019 0x140dc4c10
void Actor::PollItemEquip(bool abForceEquipC) {
  if (pCurrentProcess &&
      (pCurrentProcess->IsWeaponSubgraphFinishedLoading(*this) ||
       (!AIProcess_CurrentlyLoadingWeaponSet(pCurrentProcess) && abForceEquipC))) {
    pCurrentProcess->ClearUnusedWeaponAnimationSet(*this);
    if (methods->ShouldHandleEquipNow(this)) {
      pCurrentProcess->ClearItemEquipQueued();
      bool inFurniture = ActorUtils::InCanUseForCombatFurniture(*this);
      bool bmanualGraphChange = !inFurniture;
      unsigned state = nWeaponState;
      if ((state == 2 || state == 3) && AIProcess_QAllowForceReadyWeapon(pCurrentProcess)) {
        bool graphBusy = false;
        if (!inFurniture && !ShouldBeRagdolled() &&
            !QSyncManager()->IsReferenceInSynchronizedScene(GetHandle()) &&
            !(graph.methods->GetGraphVariableImpl(&graph, ManualGraphChange,
                                                  graphBusy) &&
              graphBusy)) {
          BGSDefaultObjectManager &defaultObjects = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
          TESActionData actionData(ActionInput::Normal, this,
                                   defaultObjects.objects[72], 0);
          pCurrentProcess->SetProcessingForceEquip(true);
          if (actionData.DoIt())
            bmanualGraphChange = false;
          else {
            TESActionData actionData2(ActionInput::Normal, this,
                                      AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0);
            actionData2.DoIt();
          }
        }
      } else if ((state == 5 || state == 0) &&
                 !pCurrentProcess->HasDefaultAnimationSet())
        PollDefaultArchetypeChange(true);
      if (bmanualGraphChange)
        pCurrentProcess->SetWeaponBonesCulled(*this, false, AllWeaponBones);
      if (state == 2 || state == 3)
        pCurrentProcess->SetArchetypeChangeType(NoPendingChange);
    } else if (!methods->IsDead(this, true))
      pCurrentProcess->QueueItemEquip();
  }
}
}   // namespace ns_Actor_PollItemEquip

// @f4 0x140dc4f30  game/ai/Actor.cpp:31443
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_Actor_SetupGraphTweener {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf



class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &rot);
};

class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform() : scale(1.0f) {}
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle,
                                    float afYAngle, NiMatrix3 &arOutRotation);
}

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[0].m_dataOffset);
  }
};

class hkbCharacter {
public:
  char pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  void setWorldFromModel(const hkQsTransformf &worldFromModel) {
    m_generatorOutput->accessWorldFromModel() = worldFromModel;
  }
};

namespace AnimationSystemUtils {
struct GetAnimCharacterFunctor {
  hkbCharacter *pCharacter;
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
} // namespace AnimationSystemUtils

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  template <class F> void ForEachAnimationGraph(F &arFunctor);
  long refCount;
};

struct ManagerPtr {
  BSAnimationGraphManager *ptr;
  BSAnimationGraphManager *operator->() const { return ptr; }
  ~ManagerPtr() {
    BSAnimationGraphManager *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
};

class IAnimationGraphManagerHolder {
public:
  virtual void vf00();
  virtual void NotifyAnimationGraphImpl();
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl();
  virtual bool GetAnimationGraphManager(ManagerPtr &arManager) const;
  bool SetGraphVariable(const BSFixedString &arVariable,
                        const NiQuaternion &arValue);
};
extern bool IAnimationGraphManagerHolder_SetGraphVariable_NiPoint3(IAnimationGraphManagerHolder *self,
                          const BSFixedString &arVariable,
                          const NiPoint3 &arValue);

extern const BSFixedString FixedStrings_strTweenPosition;
extern const BSFixedString FixedStrings_strTweenRotation;
extern __m128 DirectX_g_XMMask3;

class Actor {
public:
  char pad00[0x48];
  IAnimationGraphManagerHolder animHolder;
  char pad50[0xc0 - 0x50];
  NiPoint3 angle;
  float pad_cc;
  NiPoint3 location;
  void SetupGraphTweener(const NiPoint3 &arTargetLocation,
                         const NiPoint3 &arTargetOrient);
};

// src: PC_PDB_2019 0x140dc4f30
void Actor::SetupGraphTweener(const NiPoint3 &arTargetLocation,
                              const NiPoint3 &arTargetOrient) {
  ManagerPtr spanimGraph;
  spanimGraph.ptr = 0;
  animHolder.GetAnimationGraphManager(spanimGraph);
  if (spanimGraph.ptr) {
    NiMatrix3 currentRot;
    MovementUtils::ComputeRotationFromEulerAngles(arTargetOrient.z, 0.0f, 0.0f,
                                                  currentRot);
    NiQuaternion rotation;
    rotation.FromRotation(currentRot);
    IAnimationGraphManagerHolder_SetGraphVariable_NiPoint3(&animHolder, FixedStrings_strTweenPosition, arTargetLocation);
    animHolder.SetGraphVariable(FixedStrings_strTweenRotation, rotation);
    AnimationSystemUtils::GetAnimCharacterFunctor characterFunctor;
    characterFunctor.pCharacter = 0;
    AnimationSystemUtils::VisithkbGraphFunctor<
        AnimationSystemUtils::GetAnimCharacterFunctor>
        visitFunctor = {characterFunctor};
    spanimGraph->ForEachAnimationGraph(visitFunctor);
    hkbCharacter *pCharacter = characterFunctor.pCharacter;
    NiTransform refTransform;
    MovementUtils::ComputeRotationFromEulerAngles(angle.z, angle.x, angle.y,
                                                  refTransform.rotate);
    refTransform.translate = location;
    refTransform.scale = 1.0f;
    hkQsTransformf refTransformHK;
    NiQuaternion quat;
    quat.FromRotation(refTransform.rotate);
    refTransformHK.m_rotation.m_vec(0) = quat.x;
    refTransformHK.m_rotation.m_vec(1) = quat.y;
    refTransformHK.m_rotation.m_vec(2) = quat.z;
    refTransformHK.m_rotation.m_vec(3) = quat.w;
    refTransformHK.m_rotation.normalize();
    __m128 translateAndScale = _mm_load_ps(&refTransform.translate.x);
    refTransformHK.m_translation.m_quad =
        _mm_and_ps(translateAndScale, DirectX_g_XMMask3);
    refTransformHK.m_scale.m_quad =
        _mm_shuffle_ps(translateAndScale, translateAndScale, 255);
    pCharacter->setWorldFromModel(refTransformHK);
  }
}
}   // namespace ns_Actor_SetupGraphTweener
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
