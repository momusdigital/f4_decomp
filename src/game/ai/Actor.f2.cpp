// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValue.h"
#include "MagicTarget.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "Actor.h"
#include <float.h>
#include "BSTArray.h"
#include "IMovementState.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include <cfloat>
#include <cmath>
#include "hkPlanarPrelude.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "NiPoint3A.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/DetectionFormulaData.h"
#include "BSSoundHandle.h"
#include "shared/TESObjectWEAP.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "ActorState.h"
#include "IMovementInterface.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/HandleManager.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSTSingletonImplicit.h"
#include "shared/FACTION_RANK.h"
#include "BSTArray_inst.h"
#include "fields/Actor.h"
#include "shared/TESCondition.h"
#include "types/PackageLocation.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
#include "types/RACE_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ActorMover.h"
#include "types/BGSSoundOutput.h"
#include "types/DialogueResponse.h"
#include "types/TESTopicInfo.h"
#include "types/DialogueItem.h"
#include "types/NiNode.h"
#include "types/TESFaction.h"
#include "types/ExtraFactionChanges.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BGSListForm.h"
#include "types/BGSOutfit.h"
#include "types/GROUP_REACTION.h"
#include "types/TESFullName.h"
#include "types/FACTION_DATA.h"
#include "types/BSFixedStringCS.h"
#include "types/SubtitleManager.h"
#include "types/CombatUtilities.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BGSAction.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiTimeController.h"
#include "shared/NiTNewInterface.h"
#include "types/TESReactionForm.h"
#include "types/TESObjectCELL.h"
#include "types/TESTopic.h"
#include "types/Calendar.h"
#include "types/BSPathingGoal.h"
#include "enums/ACTOR_STANCE_LOCATION.h"
#include "enums/BSContainer.h"
#include "enums/BUMP_TYPE.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/FLY_STATE.h"
#include "enums/Rumble.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140d6e4c0  game/ai/Actor.cpp:35810
namespace ns_ActorSounds_FadeAwakeSound {
class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    BSSoundHandle():iSoundID(~0u),bAssumeSuccess(false),eState(0){}
    bool FadeVolume(float,unsigned short,unsigned short,unsigned short);
};
struct BGSAwakeSoundData {
    enum State { NORMAL=0 };
    BSSoundHandle hSound;
    unsigned int uiSoundFormID;
    float fVolume;
    State eState;

};
class ExtraDataList { public: bool GetCreatureAwakeSound(BGSAwakeSoundData&) const; void SetCreatureAwakeSound(const BGSAwakeSoundData*); };
class TESObjectREFR {
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void AddChange(unsigned int flags);
    unsigned char unknown08[248];
    ExtraDataList* spExtraList;
};
class Actor : public TESObjectREFR {};
namespace ActorSounds { void FadeAwakeSound(Actor&,float,unsigned short); }
// src: PC_PDB_2019 0x140d6e4c0
void ActorSounds::FadeAwakeSound(Actor& arActor,float afVolume,unsigned short auiFadeMS) {
    BGSAwakeSoundData localData={BSSoundHandle(),0,1.0f,BGSAwakeSoundData::NORMAL};
    if(arActor.spExtraList->GetCreatureAwakeSound(localData) || afVolume<1.0f) {
        localData.fVolume=afVolume;
        if(afVolume<1.0f) arActor.AddChange(0x80000000u);
        if(localData.eState==BGSAwakeSoundData::NORMAL) localData.hSound.FadeVolume(afVolume,auiFadeMS,0,0);
        arActor.spExtraList->SetCreatureAwakeSound(&localData);
    }
}


}   // namespace ns_ActorSounds_FadeAwakeSound

// @f4 0x140d704e0  game/ai/Actor.cpp:20077
uint64_t ActorState_DoGetMoveModeBits(uint64_t, uint32_t);
float TESObjectREFR_GetRelevantWaterHeight(uint64_t);
uint64_t AIProcess_GetLocationOffsetByWaterLevel(uint64_t, uint64_t);

extern float real_ff7fffff;

uint64_t Actor_GetLocationOnActor(uint64_t self)
{
    const uint64_t callResult211 = ActorState_DoGetMoveModeBits((self + 0x128), 0x400);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const float callResult331 = TESObjectREFR_GetRelevantWaterHeight(self);
        const float value381 = real_ff7fffff;
        if (!(callResult331 == value381)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(self + 0x300);
            if (!(value471 == 0)) {
                return AIProcess_GetLocationOffsetByWaterLevel(value471, self);
            } else {
                return self + 0xd0;
            }
        } else {
            return self + 0xd0;
        }
    } else {
        return self + 0xd0;
    }
}

// @f4 0x140d70870  game/ai/Actor.cpp:20599
namespace ns_Actor_InitLightingPropertyPtr {
class NiNode;
class BSLightingShaderProperty;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const void* GetViewerStrings();
    virtual NiNode* IsNode();

    unsigned char unmodeledObjectState[8];
    BSFixedString name;
    unsigned char unmodeledSceneState[0xa4];
    float worldBoundRadius;
    unsigned char unmodeledRenderState[0x60];
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        const void* vtable;
        NiAVObject** entries;
        uint16_t capacity;
        uint16_t endIndex;
        uint16_t count;
        uint16_t growBy;
    } children;
};

class BSLightingShaderProperty {
public:
    static BSLightingShaderProperty* FindPerPixelLighting(NiNode*);
};

class AIProcess {
public:
    void SetLightingShaderProperty(BSLightingShaderProperty*);
};

class Actor {
public:
    void InitLightingPropertyPtr(NiAVObject* object);

private:
    unsigned char unmodeledReferenceState[0x300];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d70870
void Actor::InitLightingPropertyPtr(NiAVObject* apObject) {
    if (currentProcess && apObject) {
        NiNode* root = apObject->IsNode();
        BSLightingShaderProperty* lighting = nullptr;
        if (root) {
            NiNode* lightingRoot = nullptr;
            for (unsigned index = 0; index < root->children.endIndex && !lightingRoot; ++index) {
                NiAVObject* child = root->children.entries[index];
                if (child) {
                    const char* name = child->name.QString();
                    if (name && _strnicmp(name, "BIP", 3) != 0) {
                        NiNode* node = child->IsNode();
                        if (node && node->children.endIndex && 0.0f != node->worldBoundRadius) {
                            lighting = BSLightingShaderProperty::FindPerPixelLighting(node);
                            if (lighting) {
                                lightingRoot = node;
                            }
                        }
                    }
                }
            }
            if (!lightingRoot) {
                lightingRoot = root;
            }
            if (!lighting) {
                lighting = BSLightingShaderProperty::FindPerPixelLighting(lightingRoot);
            }
            currentProcess->SetLightingShaderProperty(lighting);
        }
    }
}
}   // namespace ns_Actor_InitLightingPropertyPtr

// @f4 0x140d71850  game/ai/Actor.cpp:2373
namespace ns_Actor_BreathesUnderwater {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

struct Actor {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" bool Actor_BreathesUnderwater(Actor* self)
{
    void* obj = BSTSingletonImplicit_ActorValue_QInstance(self);
    void* vtable = self->vtable58;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x280);
    float result = reinterpret_cast<float(*)(void*, void*)>(reinterpret_cast<void**>(vtable)[1])(&self->vtable58, arg);
    return result != 0.0f;
}
}   // namespace ns_Actor_BreathesUnderwater

// @f4 0x140d720c0  game/ai/Actor.cpp:17395
namespace ns_Actor_SetHeading_float {
// src: PC_PDB_2019 0x140d720c0
// Actor::SetHeading: gives the actor a new heading. The heading is accepted only
// when the actor's animation state allows a free turn and the movement
// controller is not already running an animation on the actor. The requested
// angle is wrapped into one full turn before it is handed to the reference.

// A node of the animation graph.
class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool IsPlaying();   // 0x20
};

// The movement of one actor: the animation graph node and the path it walks.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void vf02();
    virtual IMovementMotionDrivenControl* GetNode(const BSFixedString& arName);   // 0x18
};

// The animation state of an actor. The state word packs the animation stage and
// the movement stage, four bits each.
class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate(); virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation();
    virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int IsStateLocked();    // 0x120

    uint32_t m_uiState;             // 0x08 (0x130 in an Actor): packed stage words
};



// A set of flags held in one word, read one bit at a time.
class ActorFlags
{
public:
    bool IsSet(uint32_t auiBit) const { return ((m_uiFlags >> auiBit) & 1) != 0; }

    uint32_t m_uiFlags;     // 0x00
};

// A creature or a person in the world.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    void SetHeading(float afAngle);

    char m_kActor[0x198];                           // 0x138
    ActorFlags m_uFlags;                            // 0x2d0
    char m_kActorTwo[0x44];                         // 0x2d4
    MovementControllerNPC* spMovementController;    // 0x318
};

extern "C" const float DEG_360_Actor;               // one full turn, in degrees
extern "C" BSFixedString IMovementMotionDrivenControl_TypeString;             // the name of the idle animation

void Actor::SetHeading(float afAngle)
{
    uint32_t uiStage = (m_uiState >> 17) & 0xF;

    // Only the free standing stages take a new heading directly; the other
    // stages need the animation state to release the actor first.
    if (!(uiStage == 0 || uiStage == 4 || uiStage == 7 || uiStage == 8))
    {
        if (uiStage != 6)
            return;
        if (IsStateLocked() == 0)
            return;
    }

    // While the movement controller is running an animation of its own, the
    // heading belongs to that animation.
    if (m_uFlags.IsSet(4)
        || (((m_uiState >> 21) & 0xF) != 0 && ((m_uiState >> 21) & 0xF) != 7))
    {
        MovementControllerNPC* pController = spMovementController;
        if (!pController)
            return;

        IMovementMotionDrivenControl* pNode = pController->GetNode(IMovementMotionDrivenControl_TypeString);
        if (!pNode)
            return;

        if (pNode->IsPlaying())
            return;
    }

    float fAngle = fmodf(afAngle, DEG_360_Actor);
    if (fAngle < 0.0f)
        fAngle += DEG_360_Actor;

    SetAngleOnReferenceZ(fAngle);
}
}   // namespace ns_Actor_SetHeading_float

// @f4 0x140d72190  game/ai/Actor.cpp:29114
namespace ns_Actor_SetHeading_TESObjectREFR {
// Actor_SetHeading_TESObjectREFR: turns the actor to face the target: takes the offset to the target and, when
// it is not straight up or down, sets the heading computed from it.

struct HeadingVector
{
    float x;
    float y;
    float z;
};

float NiPoint3_GetZAngleFromVector(HeadingVector* a_vector);

struct FacingActor
{
    void Actor_SetHeading_TESObjectREFR(const FacingActor* a_target);
    void Actor_SetHeading_float(float a_heading);

    unsigned char pad00[0xd0];
    __m128 position;
};

void FacingActor::Actor_SetHeading_TESObjectREFR(const FacingActor* apTargetReference)
{
    __m128 offset = _mm_sub_ps(apTargetReference->position, position);
    HeadingVector movedir;
    movedir.x = _mm_cvtss_f32(offset);
    movedir.y = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0x55));
    movedir.z = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0xaa));
    if (movedir.x != 0.0f || movedir.y != 0.0f) {
        Actor_SetHeading_float(NiPoint3_GetZAngleFromVector(&movedir));
    }
}
}   // namespace ns_Actor_SetHeading_TESObjectREFR

// @f4 0x140d73430  game/ai/Actor.cpp:35165
namespace ns_Actor_CalculateIsFacingActor {
// src: PC_PDB_2019 0x140d73430 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// NI_PI (src: PDB 1.10.155), a header constant of each unit
const float NI_PI = 3.1415926535897932f;

// TWOPI and RAD_TO_DEG (src: PDB 1.10.155), header constants of the unit, which the shared map does not name
extern const float TWOPI_Actor;
extern const float RAD_TO_DEG_Actor;


// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};


// src: PDB 1.10.155 (member, GetWorldTranslate, GetWorldRotate)
class NiAVObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }

    uint8_t unknown000[0x70];
    NiTransform m_kWorld;  // 70
};

// src: PDB 1.10.155 (GetHeadNode, GetLookAt)
class AIProcess
{
public:
    NiAVObject* GetHeadNode();      // AIProcess::GetHeadNode (src: PDB 1.10.155)
    bool GetLookAt() const;       // AIProcess::GetLookAt (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};


// src: PDB 1.10.155 (base, virtual slots 1-4, QClassType)
class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetMovementSpeed() const = 0;
    virtual const NiPoint3& GetMovementDirection() const = 0;
    virtual const NiPoint3& GetRotationSpeed() const = 0;
    virtual void GetPredictedLocation(NiPoint3&) const = 0;

    // IMovementQueryDeltas::TypeString (src: PDB 1.10.155), the name the interface is registered under, which the
    // shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryDeltas_TypeString;

inline const BSFixedString& IMovementQueryDeltas::QClassType()
{
    return IMovementQueryDeltas_TypeString;
}


// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};


// src: PDB 1.10.155 (member, QUsesHeadTrackAnims): bit 15 of the race's flags, which the game's copy of the
// accessor (0x1408a9890) tests
class TESRace
{
public:
    bool QUsesHeadTrackAnims() const { return (Data.iFlags & 0x8000) != 0; }

    uint8_t unknown000[0x180];
    RACE_DATA Data;  // 180
};

// FixedStrings::strLookAtOutOfRange (src: PDB 1.10.155), which the shared map does not name
extern const BSFixedString FixedStrings_strLookAtOutOfRange;

// src: PDB 1.10.155 (the destructor in slot 0, GetGraphVariableImpl in slot 21, GetGraphVariable); the other slots
// by their offset
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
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
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

    bool GetGraphVariable(const BSFixedString& name, bool& value) const { return GetGraphVariableImpl(name, value); }
};


class BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent
{
    class Event;
}


// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t GetAnimationGraphManagerImpl[0x10];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    uint8_t DoFailedToLoadGraph[0x70];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (base, members, GetRace, CalculateIsFacingActor)
class Actor : public TESObjectREFR
{
public:
    TESRace* GetRace() const { return pRace; }

    bool CalculateIsFacingActor(TESObjectREFR* apTarget) const;

    uint8_t unknown110[0x1F0];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x10];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;  // 318
    uint8_t unknown320[0xF8];
    TESRace* pRace;  // 418
};

// src: f4decomp symbol map (the game settings this function reads)
extern SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue;
extern SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue;

// Whether the actor's head faces the target closely enough to start a scene's dialogue: the heading from the head to
// the target against the head's own heading, within the game setting's angle (a wider one while the actor moves at
// speed); outside it, the actor still counts as facing unless its head tracking reports the look-at out of range.
bool Actor::CalculateIsFacingActor(TESObjectREFR* apTarget) const
{
    bool bfacing = true;
    NiAVObject* pheadNode = pCurrentProcess ? pCurrentProcess->GetHeadNode() : 0;
    if (pheadNode)
    {
        float fangleX = 0.0f;
        float fangleY = 0.0f;
        float fangleZ = 0.0f;
        NiPoint3 vec = apTarget->data.Location - pheadNode->GetWorldTranslate();
        pheadNode->GetWorldRotate().ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
        // the angle between the heading to the target and the head's own heading, folded into 0..pi
        float fangle = vec.GetUnclampedZAngleFromVector() - fangleZ;
        if (fangle != 0.0f)
        {
            if (fangle < 0.0f)
            {
                if (fangle > -NI_PI)
                    fangle = -fangle;
                else
                    fangle += TWOPI_Actor;
            }
            else if (fangle > NI_PI)
            {
                fangle = TWOPI_Actor - fangle;
            }
        }
        fangle = fabsf(fangle * RAD_TO_DEG_Actor);

        float fmaxAngle = fAIMaxAngleRangeToStartSceneDialogue.uValue.f;
        bool bmoving = false;
        if (spMovementController.GetPtr())
        {
            IMovementQueryDeltas* pdeltas = spMovementController->GetInterface<IMovementQueryDeltas>();
            if (pdeltas)
                bmoving = pdeltas->GetMovementSpeed() >= 5.0f;
        }
        if (bmoving)
            fmaxAngle = fAIMaxAngleRangeMovingToStartSceneDialogue.uValue.f;
        if (fangle > fmaxAngle)
            bfacing = false;
    }

    if (!bfacing)
    {
        bool boutOfRange = false;
        if (GetRace()->QUsesHeadTrackAnims() && pCurrentProcess->GetLookAt())
            GetGraphVariable(FixedStrings_strLookAtOutOfRange, boutOfRange);
        bfacing = !boutOfRange;
    }
    return bfacing;
}
}   // namespace ns_Actor_CalculateIsFacingActor

// @f4 0x140d75b80  game/ai/Actor.cpp:26912
namespace ns_Actor_SetParentCell {
typedef uint64_t vfunc_t(...);

class Actor;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class bhkCharacterController;
class hknpCharacterContext;
namespace hknpCharacterState {
enum hknpCharacterStateType {};
}
namespace Workshop { bool IsMovingItem(TESObjectREFR &); }
class Actor {
public:
    virtual void SetParentCell(TESObjectCELL * apCell);
};
class TES {
public:
    float GetWaterHeight(NiPoint3 const &);
};
class TESObjectCELL {
public:
    bool IsLastLockListActorLeaving(Actor &);
    void SetWarnToLeave(bool);
};
class TESObjectREFR {
public:
    virtual void SetParentCell(TESObjectCELL *);
    float GetRelevantWaterHeight() const;
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

extern int64_t pSaveLoadGame;
extern uint8_t * tes_2;
extern float fBS2HkScaleSC_Actor;
extern uint8_t NiPoint3_ZERO;
extern __declspec(thread) char TESDataHandler_bSaveLoad;

bool TESObjectCELL_GetWaterHeight(uint8_t *, uint8_t *, float *, uint8_t *);

bool TESObjectCELL_EnumReferencesCloseToPoint(uint8_t *, uint8_t *, float, uint8_t *, float, vfunc_t *, int64_t);

bool AIProcessUtils_LockDoorsatLocation(uint8_t *, int64_t);

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }
inline bool HasFlag0(int64_t p) { return p != 0 && (*(uint8_t *)(p + 0x20) & 1) != 0; }
inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x140d75b80
void Actor::SetParentCell(TESObjectCELL * apCell)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCell;
    uint8_t *this_00;
    bool v1;
    uint32_t v2;
    uint8_t *v3;
    int64_t v4;
    float v5;

    this_00 = *(uint8_t **)(self + 0xb8);
    if (a1 != this_00) {
        if ((!bit_1(*(uint32_t *)(pSaveLoadGame + 0x360))) && (TESDataHandler_bSaveLoad == '\0')) {
            if ((this_00 != (uint8_t *)0x0) && ((((uint8_t)this_00[0x40] & 1) != 0 && (v1 = ((TESObjectCELL *)(this_00))->IsLastLockListActorLeaving(*(Actor *)(self)), v1)))) {
                TESObjectCELL_EnumReferencesCloseToPoint (this_00,(uint8_t *)&NiPoint3_ZERO,3.402823466e+38f,(uint8_t *)&NiPoint3_ZERO, 3.402823466e+38f,(vfunc_t (__cdecl *))(AIProcessUtils_LockDoorsatLocation),(int64_t)self);
                ((TESObjectCELL *)(this_00))->SetWarnToLeave(false);
            }
            *(uint64_t *)(self + 0x330) = 0;
        }
        ((TESObjectREFR *)(self))->TESObjectREFR::SetParentCell((TESObjectCELL *)(a1));
        if (a1 != (uint8_t *)0x0) {
            if (!((*(uint8_t **)(self + 0x300) == (uint8_t *)0x0) || (v3 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCharController())), v3 == (uint8_t *)0x0))) {
                v5 = ((TESObjectREFR *)(self))->GetRelevantWaterHeight();
                *(float *)(v3 + 800) = fBS2HkScaleSC_Actor * v5;
                if (((bit_7(*(uint32_t *)(*(int64_t *)(self + 0x418) + 0x1a0))) && (v2 = ((uint32_t)(((hknpCharacterContext *)((uint8_t *)(v3 + 0x2a0)))->getState())), v2 == 5)) && ((v5 = ((TESObjectREFR *)(self))->GetRelevantWaterHeight(), v5 == -3.402823466e+38f && (*(int64_t *)(self + 0xf0) != 0)))) {
                    if (*(uint8_t **)(self + 0xb8) != (uint8_t *)0x0) {
                        TESObjectCELL_GetWaterHeight(*(uint8_t **)(self + 0xb8),(uint8_t *)(self + 0xd0), (float *)(*(int64_t *)(self + 0xf0) + 0x18), (uint8_t *)0x0);
                    }
                    else {
                        v5 = ((TES *)(tes_2))->GetWaterHeight(*(NiPoint3 const *)((uint8_t *)(self + 0xd0)));
                        *(float *)(*(int64_t *)(self + 0xf0) + 0x18) = v5;
                    }
                }
            }
            else {
                if (((!(*(int64_t *)(self + 0xf0) != 0 ? (bool)(*(uint8_t *)(*(int64_t *)(self + 0xf0) + 0x20) & 1) : false)) && (v4 = (*(int64_t (**)(uint8_t *))(*(int64_t *)self + 0x460))(self), v4 != 0)) && ((((this_00 == (uint8_t *)0x0 || (1 < (uint8_t)((char)this_00[0x44] - 7U))) && ((uint8_t)((char)a1[0x44] - 7U) <= 1)) && (v1 = Workshop::IsMovingItem(*(TESObjectREFR *)(self)), !v1)))) {
                    (*(void (**)(uint8_t *))(*(int64_t *)self + 0x428))(self);
                }
            }
        }
    }
    return;
}
}   // namespace ns_Actor_SetParentCell

// @f4 0x140d7a100  game/ai/Actor.cpp:12040
// The element type whose share of the total weight is being computed.
struct ShareKey;

// Embedded weight table: reports a per-key weight and the total weight.
struct WeightTable
{
    virtual void Unused();                        // vtable slot 0
    virtual float WeightOf(const ShareKey *key);   // vtable slot 1
    virtual float TotalWeight();                  // vtable slot 2
};

// Holder whose weight table lives at offset 0x58.
struct WeightHolder
{
    char pad_0000[0x58];
    WeightTable table;  // at 0x58
};

// Returns key's share of the total weight, or 1.0 when the total is zero.
float Actor_GetActorValuePercentage(WeightHolder *holder, const ShareKey *key)
{
    float total = holder->table.TotalWeight();
    if (total != 0.0f)
        return holder->table.WeightOf(key) / total;
    return 1.0f;
}

// @f4 0x140d7a170  game/ai/Actor.cpp:12051
namespace ns_Actor_GetActorValuePercentage_float {
extern const float real_3f800000; // 1.0

// An embedded scale source: slot 2 returns the divisor.
struct Scale
{
    virtual void  unk00();
    virtual void  GetFormComponentType();
    virtual float Get(); // slot 2
};

struct Actor
{
    float Actor_GetActorValuePercentage_float(void* unused, float value);

    uint8_t         unk00[0x58];
    Scale scale; // 0x58
};

// The value divided by the scale, or 1 when the scale is zero.
float Actor::Actor_GetActorValuePercentage_float(void* arInfo, float afValue)
{
    float d = scale.Get();
    if (d != 0.0f)
    {
        return afValue / d;
    }
    return real_3f800000;
}
}   // namespace ns_Actor_GetActorValuePercentage_float

// @f4 0x140d7a1c0  game/ai/Actor.cpp:12058
namespace ns_Actor_GetStaminaPercentage {
// src: PC_PDB_2019 0x140d7a1c0

class ActorValueInfo;

class ActorValue {
public:
    char pad[0x240];
    const ActorValueInfo* Stamina;
};


struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFRBase {
public:
    virtual void vfn0() throw();
    char pad08[0x18];
    BSHandleRefObject m_refObject;
    char pad30[0x28];
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() throw();
    virtual float GetActorValue(const ActorValueInfo& av) const throw();
    virtual float GetPermanentActorValue(const ActorValueInfo& av) const throw();
};

class Actor;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* rc = &m_pObject->m_refObject;
            if (((_InterlockedExchangeAdd(&rc->m_refCount, -1) - 1) & 0x3ff) == 0) {
                ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
            }
        }
    }
    operator T*() const throw() { return m_pObject; }
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    bool GetControllingActor(NiPointer<Actor>& aOut) throw();
    float GetStaminaPercentage() throw();
};

// src: PC_PDB_2019 0x140d7a1c0
float Actor::GetStaminaPercentage() throw()
{
    int ret = 0;
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        const ActorValueInfo* stamina = BSTSingletonImplicit<ActorValue>::QInstance().Stamina;
        Actor* actor = spactor;
        float max = actor->GetPermanentActorValue(*stamina);
        if (max == 0.0f || (actor->GetActorValue(*stamina) / max) != 0.0f) {
            ret = 1;
        }
    }
    return (float)ret;
}
}   // namespace ns_Actor_GetStaminaPercentage

// @f4 0x140d7a290  game/ai/Actor.cpp:12066
namespace ns_Actor_GetHealthPercentage {
extern const float real_3f800000;

class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* health;     // 0xd8
};


class ActorValueOwner
{
public:
    virtual void Slot00();
    virtual float GetValue(ActorValueInfo* apInfo);         // +0x08
    virtual float GetPermanentValue(ActorValueInfo* apInfo); // +0x10
};

class Actor
{
public:
    float GetHealthPercentage() const;

    char pad00[0x58];
    ActorValueOwner avOwner;    // 0x58
};

// src: PC_PDB_2019 0x140d7a290
float Actor::GetHealthPercentage() const
{
    ActorValueInfo* health = BSTSingletonImplicit<ActorValue>::QInstance().health;
    ActorValueOwner* owner = const_cast<ActorValueOwner*>(&avOwner);
    float max = owner->GetPermanentValue(health);
    if (max != 0.0f)
        return owner->GetValue(health) / max;
    return real_3f800000;
}
}   // namespace ns_Actor_GetHealthPercentage

// @f4 0x140d7a310  game/ai/Actor.cpp:12074
namespace ns_Actor_GetHealthPercentage_float {
// src: PC_PDB_2019 0x140d7a310

struct Actor {
    float GetHealthPercentage(float afValue) const;
};

struct ActorValueOwner {
    virtual void Slot0() {}
    virtual void GetActorValue() {}
    virtual float GetValue(const void* actorValue) const;
};

extern float real_3f800000;
void* BSTSingletonImplicit_ActorValue_QInstance(void);

float Actor::GetHealthPercentage(float afValue) const
{
    char* singleton = static_cast<char*>(BSTSingletonImplicit_ActorValue_QInstance());
    const ActorValueOwner* owner =
        reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    const void* healthAV = *reinterpret_cast<void* const*>(singleton + 0xd8);
    float value = owner->GetValue(healthAV);
    if (value != 0.0f) {
        return afValue / value;
    }
    return real_3f800000;
}
}   // namespace ns_Actor_GetHealthPercentage_float

// @f4 0x140d7a4e0  game/ai/Actor.cpp:16372
extern "C" float real_42c80000;

extern "C" float Actor_GetPercentVoiceDone(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float a = *reinterpret_cast<float*>(p + 0x390);
    float zero = 0.0f;
    if (a > zero) {
        float b = *reinterpret_cast<float*>(p + 0x38C);
        if (b > zero && b < a) {
            return ((a - b) / a) * real_42c80000;
        }
    }
    return zero;
}

// @f4 0x140d7a5d0  game/ai/Actor.cpp:2901
namespace ns_Actor_GetSpeedMult {
extern const float real_3c23d70a; // scale
extern const float real_3f800000; // 1.0

struct Data
{
    uint8_t unk000[0x238];
    void*   key; // 0x238
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Actor;
Data* BSTSingletonImplicit_ActorValue_QInstance(Actor* object);

struct Actor
{
    float Actor_GetSpeedMult();

    uint8_t             unk00[0x58];
    Evaluator evaluator; // 0x58
};

// The scaled magnitude of the evaluated value, or 1 when it is zero.
float Actor::Actor_GetSpeedMult()
{
    Data* data = BSTSingletonImplicit_ActorValue_QInstance(this);
    float v = fabsf(evaluator.Evaluate(data->key)) * real_3c23d70a;
    if (v != 0.0f)
    {
        return v;
    }
    return real_3f800000;
}
}   // namespace ns_Actor_GetSpeedMult

// @f4 0x140d7a620  game/ai/Actor.cpp:2911
namespace ns_Actor_GetAnimationMult {
class SingletonData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* key;
};

SingletonData* BSTSingletonImplicit_ActorValue_QInstance();

class ValueProvider {
public:
    virtual void v000();
    virtual float GetValue(void* key);
};

class Actor {
public:
    float Actor_GetAnimationMult();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ValueProvider provider;
};

// Returns the provider's value for the singleton's key as a fraction (percent / 100), or 1 when it is zero.
float Actor::Actor_GetAnimationMult()
{
    void* key = BSTSingletonImplicit_ActorValue_QInstance()->key;
    float result = fabsf(provider.GetValue(key)) * 0.01f;
    return result != 0.0f ? result : 1.0f;
}
}   // namespace ns_Actor_GetAnimationMult

// @f4 0x140d7a6c0  game/ai/Actor.cpp:5837
namespace ns_Actor_Process {
class Actor;
class ActorValueInfo;
class BGSScene;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetHealth() const { return *health; }

private:
    char beforeHealth[0xd8];
    const ActorValueInfo* health;
};


template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

extern "C" const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

class MenuTopicManager {
public:
    char beforeActivationActor[0x18];
    BSPointerHandle<Actor> activationActor;
};


class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    void RemovePlayerCrimeListExtra(Actor*);
    void CheckRemoveRunOnceDayPackage(char);
};

enum ACTOR_LIFE_STATE {
    kAlive = 0,
    kDead = 2,
    kUnconscious = 3,
    kRecycle = 5,
    kEssentialDown = 7
};

class TESBoundObject;
class TESObjectREFR {
public:
    bool GetRefRespawns() const;
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    bool IsInitiallyDisabled() const { return ((formFlags >> 11) & 1) != 0; }

protected:
    struct VTable {
        void (*beforeSoundCallback[0x288 / 8])();
        void (*UpdateSoundCallBack)(Actor*, bool);
        void (*beforeCurrentScene[(0x2e0 - 0x290) / 8])();
        BGSScene* (*GetCurrentScene)(Actor*);
        void (*before3D[(0x460 - 0x2e8) / 8])();
        NiAVObject* (*Get3D)(const Actor*);
        void (*beforeDead[(0x600 - 0x468) / 8])();
        bool (*IsDead)(const Actor*, bool);
        void (*beforeActiveCombat[(0x7f0 - 0x608) / 8])();
        bool (*IsInActiveCombat)(const Actor*);
        void (*beforeLifeState[(0x828 - 0x7f8) / 8])();
        void (*SetLifeState)(Actor*, ACTOR_LIFE_STATE);
    };
    const VTable* vtable;
    char beforeFormFlags[0x10 - sizeof(void*)];
    uint32_t formFlags;
    char beforeRefCount[0x28 - 0x14];
    uint32_t refCount;
    char beforeActorValueOwner[0x58 - 0x2c];
    ActorValueOwner actorValueOwner;
    char beforeParentCell[0xb8 - 0x60];
    TESObjectCELL* parentCell;
    char beforeLoadedData[0xe0 - 0xc0];
    TESBoundObject* loadedData;
    char beforeExtraList[0x100 - 0xe8];
    ExtraDataList* extraList;
};

enum PACKAGE_TYPE {
    kNoPackage = -1,
    kDoNothing = 0x1b,
    kInGameDialogue = 0x1c,
    kClearMountPosition = 0x2b
};

class TESPackage {
public:
    bool IsInterruptPackage();
    PACKAGE_TYPE GetType() const { return static_cast<PACKAGE_TYPE>(type); }

private:
    char beforeType[0x24];
    signed char type;
};

class TESRace {
public:
    bool UsesMountPackages() const { return ((raceFlags >> 3) & 1) != 0; }

private:
    char beforeFlags[0x1d8];
    uint32_t raceFlags;
};

extern "C" bool BGSScene_QPlayerDialogueScene(const BGSScene*); // src: reasoned scene flag lookup

class BGSScene {
public:
    bool AllowsPackageOverride() const { return overridePackages != 0; }
    bool GetLocalPlayerPackageFlag() const { return ((sceneDataFlags >> 5) & 1) != 0; }

    char beforeFlags[0x28];
    unsigned int precedingOverrideFlags : 2;
    unsigned int overridePackages : 1;
    char beforeBaseScene[0xb0 - 0x2c];
    BGSScene* baseScene;
    uint32_t sceneDataFlags;
};

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0, kMiddleHighProcess = 1, kLowProcess = 3 };

class AIProcess;
extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess*); // src: reasoned middle-low package getter
extern "C" float AIProcess_GetEssentialDownTimer(const AIProcess*); // src: reasoned essential-down timer getter
bool HasOptionalByteAt10Offset570(const unsigned char* const*);
bool HasOptionalByteAt10Offset579(const unsigned char* const*);
bool HasOptionalDwordAt10Offset318(const unsigned int* const*);

class AIProcess {
public:
    bool HasGreeting() const
    {
        return HasOptionalByteAt10Offset570(reinterpret_cast<const unsigned char* const*>(this));
    }
    bool ShouldForceGreeting() const
    {
        return HasOptionalByteAt10Offset579(reinterpret_cast<const unsigned char* const*>(this));
    }
    bool HasQueuedGreeting() const
    {
        return HasOptionalDwordAt10Offset318(reinterpret_cast<const unsigned int* const*>(this));
    }
    float GetLastTimeProcessed() const { return lastTimeProcessed; }
    float GetAdjustedLastTimeProcessed() const { return lastTimeProcessed - timeProcessedAdjustment; }
    TESPackage* GetCurrentPackage() const { return currentPackage; }
    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processLevel); }

    bool GetLipQueued() const;
    bool ProcessGreet(Actor*, TESTopic*, TESTopicInfo*, bool, bool, bool, bool);
    void PlayQueuedGreeting(Actor*);
    bool PerformInstantInteractionAnimationIfQueued(Actor&, bool);
    void UpdateSleepTimer(Actor*);
    bool IsRunningRunOnce() const;
    bool GetEndAlarm() const;
    bool QPlayerActivationQueued() const;
    void Update(Actor*, float);
    void Update(Actor*);
    void MoveRider(Actor*);
    void ComputeLastTimeProcessed();
    void CloseEyesInstantly(Actor&);
    void ModEssentialDownTimer();
    void ClearDeathDialogue();

private:
    char beforeCurrentPackage[0x20];
    TESPackage* currentPackage;
    char beforeLastTimeProcessed[0x48 - 0x28];
    float lastTimeProcessed;
    float timeProcessedAdjustment;
    char beforeProcessLevel[0xdf - 0x50];
    unsigned char processLevel;
};

extern "C" const float real_bf800000;

class Actor : public TESObjectREFR {
public:
    void Process(float elapsed);
    bool IsFollowing(Actor*);
    void UpdateVoiceTimer(bool);
    void UpdateCommandState();
    bool ShouldRotateToTrack();
    void InitiateMovementBlockedPackage();
    void CalculateEssentialProtected();
    void UpdateLowMovement(float);
    void UpdateMagic(float);
    bool GetMoving() const;
    TESPackage* GetPackage();
    void StopMoving(float);
    void EvaluatePackage(bool, bool);
    ActorMover* GetCurrentActorMover() const;
    void RemoveEnemyFlagFromAllFactions();
    TESFaction* GetCrimeTrackingFaction() const;
    void EndInterruptPackage(bool);
    bool IsBeingRidden() const;
    void InitiateDoNothingPackage();
    void InitiateClearMountPosition();
    bool IsInCombatWithActor(Actor*) const;
    void SetEssentialDown(bool);
    void Kill(Actor*, float, bool, bool);
    bool ShouldReset(unsigned int, bool) const;
    void CheckForCellChange();

protected:
    void CanSpeak();
    AIProcess* GetCurrentProcess() const { return currentProcess; }
    BGSScene* GetCurrentScene() { return vtable->GetCurrentScene(this); }

    enum KNOCK_STATE { kKnockNormal = 0, kKnockRecovery = 7 };
    bool HasAI() const { return ((actorFlags >> 1) & 1) != 0; }
    bool PreventsSchedules() const { return ((actorFlags >> 11) & 1) != 0; }
    bool IsEssential() const { return ((actorFlags >> 26) & 1) != 0; }
    bool NeedsPackageEvaluation() const { return ((actorFlags >> 16) & 1) != 0; }
    bool NeedsImmediateEvaluation() const { return ((actorFlags >> 17) & 1) != 0; }
    bool IsMovementBlocked() const { return ((runtimeFlags >> 27) & 1) != 0; }
    bool ForcesPackageUpdate() const { return (runtimeFlags & 1) != 0; }
    bool HoldsMountPosition() const { return ((runtimeFlags >> 2) & 1) != 0; }
    bool UsesMountPackages() const { return ((runtimeFlags >> 3) & 1) != 0; }
    bool RaceUsesMountPackages() const { return race ? race->UsesMountPackages() : false; }
    bool PreventsRecovery() const { return ((runtimeFlags >> 5) & 1) != 0; }
    bool PreventsRespawn() const { return static_cast<uint8_t>(runtimeFlags >> 18) & 1; }
    bool PreventsReset() const { return static_cast<uint8_t>(runtimeFlags >> 19) & 1; }
    bool IsResetBlocked() const
    {
        bool blocked = PreventsRespawn();
        if (!blocked)
            blocked = PreventsReset();
        return blocked;
    }
    bool RunsPackageInScene() const { return ((scheduleFlags >> 3) & 1) != 0; }
    bool StopsWithoutPackage() const { return ((scheduleFlags >> 9) & 1) != 0; }

private:
    PROCESS_TYPE GetCurrentProcessType() const
    {
        return currentProcess ? currentProcess->GetProcessType() : kInvalidProcess;
    }
    float GetLastTimeProcessed() const
    {
        return currentProcess ? currentProcess->GetLastTimeProcessed() : real_bf800000;
    }
    float GetAdjustedLastTimeProcessed() const
    {
        return currentProcess ? currentProcess->GetAdjustedLastTimeProcessed() : real_bf800000;
    }
    BSPointerHandle<Actor> GetHandle()
    {
        if (!(refCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char beforeActorState[0x130 - 0x108];
    unsigned int movementState : 17;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t actorFlags;
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* currentProcess;
    char beforeDeathTimer[0x388 - 0x308];
    float deathTimer;
    char beforeDialogueState[0x39c - 0x38c];
    uint32_t dialogueState;
    float dialogueStateTimer;
    char beforeRace[0x418 - 0x3a4];
    TESRace* race;
    char beforeRuntimeFlags[0x43c - 0x420];
    uint32_t runtimeFlags;
    uint32_t scheduleFlags;
};

class PlayerCharacter : public Actor {
public:
    const BGSScene* QHoloTapeScene() const;
    bool IsSleepingorResting();
    bool GetUnderAIControl();
    AIProcess* GetPlayerProcess() const { return GetCurrentProcess(); }

    char beforeScheduleFlags[0xe02 - sizeof(Actor)];
    unsigned char scheduleFlags;
};

extern "C" char Calendar_GetDay(const Calendar*); // src: reasoned calendar day getter

class VATS {
public:
    float GetUpdateMult(const TESObjectREFR*) const;

    char beforeMode[0x40];
    int mode;
    char beforeActor[0x90 - 0x44];
    Actor* actor;
};

class ProcessLists {
public:
    void AddActorToTempChangeList(Actor*);

    char beforeEnablePackageUpdates[0x36];
    bool enablePackageUpdates;
    char beforeRunSchedules[0x214 - 0x37];
    bool bRunSchedules;
};

class TaskQueueInterface {
public:
    void QueueActorStopCombat(Actor&);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
};

namespace PowerArmor {
void Update(Actor&, float);
}

extern "C" {
extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern TES* tes_2;
extern float appTimer_fDelta;
extern float AIProcess_fCurrentGameHour;
extern const float real_3f800000;
extern bool bUseMovementBlockedPackage_uValue_str;
}

// src: offline symbol metadata
void Actor::Process(float afDelta)
{
    if (IsInitiallyDisabled() || !HasAI() ||
        (IsFollowing(pPlayer_2) && (pPlayer_2->scheduleFlags & 0x10)))
        return StopMoving(real_3f800000);

    CanSpeak();
    if (this != TESObjectREFR_pPlayerRefr || !pPlayer_2->QHoloTapeScene()) {
        UpdateVoiceTimer(false);
        vtable->UpdateSoundCallBack(this, true);
    }
    UpdateCommandState();
    if (ShouldRotateToTrack())
        actorFlags |= 1u << 22;
    else
        actorFlags &= ~(1u << 22);

    if (currentProcess) {
        if (currentProcess->HasGreeting()) {
            const bool forceGreeting = currentProcess->ShouldForceGreeting();
            const bool lipQueued = currentProcess->GetLipQueued();
            currentProcess->ProcessGreet(this, 0, 0, false, forceGreeting, lipQueued, false);
        } else if (currentProcess->HasQueuedGreeting()) {
            currentProcess->PlayQueuedGreeting(this);
        } else {
            actorFlags &= ~(1u << 24);
        }
    }

    if (currentProcess) {
        currentProcess->PerformInstantInteractionAnimationIfQueued(*this, false);
        currentProcess->UpdateSleepTimer(this);
    }
    if (IsMovementBlocked()) {
        InitiateMovementBlockedPackage();
        runtimeFlags &= ~(1u << 27);
    }
    if (GetCurrentProcessType() == kHighProcess)
        CalculateEssentialProtected();

    float updateTime = appTimer_fDelta;
    if ((GetCurrentProcessType() != kHighProcess || pPlayer_2->IsSleepingorResting()) &&
        lifeState != kUnconscious) {
        if (!pPlayer_2->IsSleepingorResting()) {
            if (AIProcess_fCurrentGameHour != GetLastTimeProcessed()) {
                if (AIProcess_fCurrentGameHour > GetLastTimeProcessed())
                    updateTime = AIProcess_fCurrentGameHour - GetAdjustedLastTimeProcessed();
                else
                    updateTime = 24.0f - (GetAdjustedLastTimeProcessed() - AIProcess_fCurrentGameHour);
                updateTime = updateTime * 3600.0f / BSTSingletonSDMBase_pinstanceS_Calendar->GetTimeScale();
            } else if (updateTime == 0.0f) {
                updateTime = afDelta;
            }
        } else {
            updateTime = afDelta;
        }
        if (updateTime < 0.0f)
            updateTime = afDelta;
        UpdateLowMovement(updateTime);
        if (!IsDeleted())
            UpdateMagic(0.0f);
    } else if (BSTSingletonSDMBase_pinstanceS_VATS->mode == 1 && this == BSTSingletonSDMBase_pinstanceS_VATS->actor) {
        updateTime *= BSTSingletonSDMBase_pinstanceS_VATS->GetUpdateMult(this);
    }

    if (dialogueStateTimer > 0.0f)
        dialogueStateTimer -= updateTime;
    else
        dialogueState = 0;

    if (!IsDeleted()) {
        if (StopsWithoutPackage() && !ForcesPackageUpdate() && GetMoving() && !vtable->IsInActiveCombat(this) &&
            (!GetPackage() || GetPackage()->GetType() == kInGameDialogue)) {
            StopMoving(real_3f800000);
        }
        if (NeedsPackageEvaluation())
            EvaluatePackage(true, NeedsImmediateEvaluation());

        if ((!vtable->IsDead(this, false) || lifeState == kRecycle) && !PreventsSchedules() &&
            BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunSchedules && lifeState != kEssentialDown) {
            GetCurrentActorMover();
            if (bUseMovementBlockedPackage_uValue_str)
                currentProcess->IsRunningRunOnce();

            if (pPlayer_2->GetPlayerProcess()->GetEndAlarm()) {
                RemoveEnemyFlagFromAllFactions();
                if (TESFaction* faction = GetCrimeTrackingFaction())
                    faction->RemoveResistArrestTimeStamp();
                extraList->RemovePlayerCrimeListExtra(this);
            }

            if ((knockState == kKnockNormal || knockState == kKnockRecovery) &&
                (BSTSingletonSDMBase_pinstanceS_ProcessLists->enablePackageUpdates ||
                 (currentProcess->GetCurrentPackage() && currentProcess->GetCurrentPackage()->IsInterruptPackage()))) {
                const TESPackage* package = currentProcess->GetCurrentPackage();
                const PACKAGE_TYPE packageType = package ? package->GetType() : kNoPackage;
                if (packageType == kDoNothing) {
                    if (currentProcess->QPlayerActivationQueued()) {
                        const uint32_t actorHandle = GetHandle().GetNativeHandle();
                        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->activationActor.GetNativeHandle() != actorHandle)
                            EndInterruptPackage(false);
                    }
                } else {
                    if (GetCurrentScene() &&
                        (!AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(currentProcess) || RunsPackageInScene()) && !ForcesPackageUpdate() &&
                        StopsWithoutPackage() && !GetCurrentScene()->AllowsPackageOverride() &&
                        !currentProcess->IsRunningRunOnce()) {
                        if (this != TESObjectREFR_pPlayerRefr || !pPlayer_2->GetUnderAIControl())
                            goto updateRider;
                        const BGSScene* scene = pPlayer_2->GetCurrentScene();
                        if (!(scene->baseScene ? BGSScene_QPlayerDialogueScene(scene->baseScene) : scene->GetLocalPlayerPackageFlag()))
                            goto updateRider;
                    }
                    if (IsBeingRidden() && (RaceUsesMountPackages() || UsesMountPackages()) &&
                        currentProcess->GetProcessType() <= kMiddleHighProcess) {
                        if (packageType != kClearMountPosition) {
                            if (HoldsMountPosition())
                                InitiateDoNothingPackage();
                            else
                                InitiateClearMountPosition();
                        }
                    } else if (afDelta > 0.0f && this != pPlayer_2) {
                        currentProcess->Update(this, afDelta);
                    } else {
                        currentProcess->Update(this);
                    }
                }
            }

        updateRider:
            ExtraDataList* runOnceData = extraList;
            runOnceData->CheckRemoveRunOnceDayPackage(Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
            currentProcess->MoveRider(this);
            if (this != TESObjectREFR_pPlayerRefr && extraList->HasExtra(0xbb) &&
                GetCurrentProcessType() <= kMiddleHighProcess) {
                PowerArmor::Update(*this, afDelta);
            }
        } else if (vtable->IsDead(this, false)) {
            if (lifeState == kDead) {
                currentProcess->ComputeLastTimeProcessed();
                deathTimer -= updateTime;
                if (currentProcess->GetProcessType() == kLowProcess && vtable->Get3D(this))
                    currentProcess->CloseEyesInstantly(*this);
            } else {
                if (!PreventsRecovery() && (!IsEssential() || !vtable->IsInActiveCombat(this) ||
                                         IsInCombatWithActor(pPlayer_2)) && lifeState == kEssentialDown) {
                    currentProcess->ModEssentialDownTimer();
                    if (!(AIProcess_GetEssentialDownTimer(currentProcess) > 0.0f)) {
                        TaskQueueInterface_pInstance->QueueActorStopCombat(*this);
                        SetEssentialDown(false);
                        currentProcess->ClearDeathDialogue();
                    }
                }
                currentProcess->Update(this);
            }
            if (!IsResetBlocked()) {
                if (lifeState == kEssentialDown) {
                    vtable->SetLifeState(this, kAlive);
                    if (!(actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetHealth()) >
                          0.0f)) {
                        Kill(0, 0.0f, true, false);
                    }
                } else if (GetRefRespawns() && !tes_2->IsCellLoaded(parentCell, false) &&
                           ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false)) {
                    BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(this);
                }
            }
        }

        if (this != pPlayer_2 && loadedData && GetCurrentProcessType() != kHighProcess)
            CheckForCellChange();
    }
}
}   // namespace ns_Actor_Process

// @f4 0x140d7c740  game/ai/Actor.cpp:6296
namespace ns_Actor_UpdateMovement {
class AIProcess;
class Actor;
class MovementControllerNPC;
class bhkCharacterController;

class VATS {
public:
    char vatsData[0x40];
    int eMode;
    char modeData[0x90 - 0x44];
    Actor *pTarget;
};

extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

enum PROCESS_TYPE { NONE = -1, HIGH = 0 };

class AIProcess {
public:
    char processData[0xdf];
    unsigned char processLevel;
    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(processLevel); }
};

extern void AIProcess_SetBumped(AIProcess *self, int aeFlag);
extern float VATS_GetUpdateMult(VATS const *self, TESObjectREFR const *apUpdatingRef);
extern void MovementControllerNPC_ProcessMessages(MovementControllerNPC *self) throw();
extern bool AIProcess_ShouldPerformQueuedMovmentTypeCache(AIProcess const *self);
extern void Actor_ForceUpdateCachedMovementType(Actor *self);
extern void Actor_UpdateMovement_Primary(Actor *self, float afTimeDelta);
extern void Actor_CalculateMountPointClear(Actor *self);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern void AIProcess_UpdatePassByCameraEffects(AIProcess *self, Actor *apActor);
extern int AIProcess_GetBumped(AIProcess const *self);
extern void AIProcess_EndBumpTimer(AIProcess *self);

struct ActorMethods {
    void *before[209];
    void (*slot209)(Actor *);
    void (*slot210)(Actor *, bhkCharacterController *);
    void (*slot211)(Actor *);
    void *mid[294 - 212];
    void (*slot294)(Actor *);
    void (*slot295)(Actor *, bhkCharacterController *);
};

class Actor {
public:
    ActorMethods *methods;
    char refrData[0x300 - 8];
    AIProcess *currentProcess;
    char actorData[0x318 - 0x308];
    MovementControllerNPC *movementController;
    char moreData[0x43c - 0x320];
    unsigned boolBits;
    PROCESS_TYPE GetProcessLevel() const { return currentProcess ? currentProcess->GetProcessLevel() : NONE; }
    bool GetBoolBit(unsigned bit) const { return ((boolBits >> bit) & 1) != 0; }
    void UpdateMovement(float afTimeDelta);
};

// src: PC_PDB_2019 0x140d7c740
void Actor::UpdateMovement(float afTimeDelta) {
    if (currentProcess)
        AIProcess_SetBumped(currentProcess, BUMP_TYPE_NONE);
    if (afTimeDelta == 0 && GetProcessLevel() == HIGH) {
        if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 && this == BSTSingletonSDMBase_pinstanceS_VATS->pTarget) {
            float fDelta = appTimer_fDelta;
            afTimeDelta = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, reinterpret_cast<TESObjectREFR *>(this)) * fDelta;
        } else
            afTimeDelta = appTimer_fDelta;
    }
    if (movementController) {
        MemoryContext context(0x4c);
        MovementControllerNPC_ProcessMessages(movementController);
    }
    if (afTimeDelta > 0) {
        methods->slot209(this);
        if (currentProcess && AIProcess_ShouldPerformQueuedMovmentTypeCache(currentProcess))
            Actor_ForceUpdateCachedMovementType(this);
        Actor_UpdateMovement_Primary(this, afTimeDelta);
        methods->slot294(this);
        if (!GetBoolBit(2))
            Actor_CalculateMountPointClear(this);
        bhkCharacterController *pController = currentProcess ? AIProcess_GetCharController(currentProcess) : 0;
        methods->slot295(this, pController);
        if (pController)
            methods->slot210(this, pController);
        methods->slot211(this);
        if (currentProcess)
            AIProcess_UpdatePassByCameraEffects(currentProcess, this);
    }
    if (AIProcess_GetBumped(currentProcess) == -1)
        AIProcess_EndBumpTimer(currentProcess);
}
}   // namespace ns_Actor_UpdateMovement

// @f4 0x140d7d980  game/ai/Actor.cpp:37428
namespace ns_Actor_SettleActorAtLocation {
class bhkCharacterController
{
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl(); virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl();
    virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl();
    virtual void SetTransformImpl(); virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl(); virtual void FinishMoveImpl(); virtual void CheckSupportImpl(); virtual void SetWorldImpl();
    virtual void GetWorldImpl(); virtual void GetBodyIdImpl(); virtual void GetBodyImpl(); virtual void SetShapeImpl();
    virtual void GetVDBAlpha(); virtual void GetCurrentCollisionsImpl();
    virtual bool RemoveFromCurrentWorld();

    bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }

    char pad_008[0x300 - 0x8];
    unsigned int iFlags;
    char pad_304[0x328 - 0x304];
    float fFallStartHeight;
    float fFallTime;
};

extern bhkCharacterController* AIProcess_GetCharController(AIProcess* self);
extern bhkCharacterController* Actor_Move(Actor* self, float afDeltaTime, const NiPoint3& arDeltaMove, bool abDefer);
extern float Actor_IsPointDeepUnderWater(const Actor* self, const NiPoint3& arPoint, TESObjectCELL* apCell,
                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterHandle);
extern void SubscribeControllerToWorld(bhkCharacterController& arCon);
extern const NiPoint3 NiPoint3_ZERO;
extern const float real_3c888889;
extern const float real_3c23d70a;

// src: PC_PDB_2019 0x140d7d980
// Actor::SettleActorAtLocation
bool Actor_SettleActorAtLocation(Actor* self)
{
    TESObjectCELL* pCell = self->pParentCell;
    bhkCharacterController* pController = self->pCurrentProcess ? AIProcess_GetCharController(self->pCurrentProcess) : 0;
    bool bSettled = false;
    if (pController)
    {
        bool bWasInWorld = pController->RemoveFromCurrentWorld();
        for (int i = 0; i < 100 && !bSettled; ++i)
        {
            Actor_Move(self, real_3c888889, NiPoint3_ZERO, false);
            pController->fFallStartHeight = 0.0f;
            pController->fFallTime = 0.0f;
            const NiPoint3& rLocation = self->data.Location;
            bSettled = Actor_IsPointDeepUnderWater(self, rLocation, pCell, 0) >= 0.7f ||
                       (pController->TestFlag(8) && fabsf(rLocation.z - self->data.Location.z) < real_3c23d70a);
        }
        if (bWasInWorld)
            SubscribeControllerToWorld(*pController);
    }
    return bSettled;
}
}   // namespace ns_Actor_SettleActorAtLocation

// @f4 0x140d7dba0  game/ai/Actor.cpp:8376
namespace ns_Actor_UpdateAnimation {
class Actor;

struct ReplayDelayArray {
    char arrayData[0x18];
    unsigned size;
};
class AIProcess {
public:
    void UpdateKnockState(Actor& arActor);
    bool IsPCapLineFired() const;
    void SetPCapVoiceFailsafeTimer(float afTime);
    DialogueItem* GetGreetingInfo();
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall);
    void SetPlayingPCap(bool abPlaying);
};
struct UpdateReplayDelay {};
extern void BSTArray_ConditionalRemove_IDLE_REPLAY_DELAY(ReplayDelayArray* self, UpdateReplayDelay* apFunctor, void* apArg);
extern float appTimer_fDelta;
extern ReplayDelayArray* AIProcess_GetReplayDelayArray(AIProcess* self);
extern float AIProcess_GetPCapVoiceFailsafeTimer(const AIProcess* self);

struct NiAVObject {
    char objectData[0x28];
    NiNode* pParent;
};

class TESObjectREFR {
public:
    virtual void UpdateAnimation(float afDelta);
    NiAVObject* Get3D() const {
        typedef NiAVObject* (*Fn)(const TESObjectREFR*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(this))[0x460 / 8])(this);
    }
    bool IsPlayingScene() const {
        typedef bool (*Fn)(const TESObjectREFR*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(this))[0x270 / 8])(this);
    }
    char refrData[0x2f8];
};
class Actor : public TESObjectREFR {
public:
    AIProcess* currentProcess;
    virtual void UpdateAnimation(float afDelta);
    void UpdateAnimationMovement(float afDelta);
    bool UpdateSkyCellSkin();
};

// src: PC_PDB_2019 0x140d7dba0
void Actor::UpdateAnimation(float afDelta)
{
    if (Get3D() && Get3D()->pParent && currentProcess) {
        TESObjectREFR::UpdateAnimation(afDelta);
        if (currentProcess) {
            ReplayDelayArray* pDelays = AIProcess_GetReplayDelayArray(currentProcess);
            if (pDelays && pDelays->size > 0) {
                UpdateReplayDelay functor;
                BSTArray_ConditionalRemove_IDLE_REPLAY_DELAY(pDelays, &functor, 0);
            }
        }
        currentProcess->UpdateKnockState(*this);
        UpdateAnimationMovement(afDelta);
        UpdateSkyCellSkin();
    }
    if (currentProcess && !currentProcess->IsPCapLineFired()) {
        if (AIProcess_GetPCapVoiceFailsafeTimer(currentProcess) == FLT_MAX)
            currentProcess->SetPCapVoiceFailsafeTimer(0.0f);
        float fTimeDelta = appTimer_fDelta;
        currentProcess->SetPCapVoiceFailsafeTimer(AIProcess_GetPCapVoiceFailsafeTimer(currentProcess) + fTimeDelta);
        if (AIProcess_GetPCapVoiceFailsafeTimer(currentProcess) >= 2.0f && !IsPlayingScene()) {
            DialogueItem* pItem = currentProcess->GetGreetingInfo();
            if (pItem) {
                DialogueResponse* pResponse = pItem->GetCurrentResponse();
                if (pResponse) {
                    BGSSoundOutput* pOutputModel = 0;
                    TESTopicInfo* pInfo = pItem->pInfo;
                    if (pInfo->QHasCustomOutputModel())
                        pOutputModel = pInfo->GetSoundOutputModel();
                    currentProcess->PlayVoiceFile(pResponse, this, pOutputModel, true);
                }
            }
            currentProcess->SetPlayingPCap(true);
            currentProcess->SetPCapVoiceFailsafeTimer(FLT_MAX);
        }
    }
}
}   // namespace ns_Actor_UpdateAnimation

// @f4 0x140d7ef90  game/ai/Actor.cpp:34286
namespace ns_Actor_CalculateCurrentVendorFaction {
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();
struct ActorBase {
  char formAndActorData[0xb8];
  FactionRanks FactionsA;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
};
void BSTArrayBase_ctor(BSTArrayBase *) throw();
void BSTArrayBase_dtor(BSTArrayBase *) throw();
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FactionUtil_IntegrateFactionArrays(FactionArray &, const FactionRanks &, const FactionRanks &) throw();
void FactionUtil_CopyFactionArray(FactionArray &, const FactionRanks &) throw();
class Actor;
extern bool ValidateVendorFaction(Actor &arActor, TESFaction *apFaction) throw();

extern float AITimer_fTimer;
struct AITimeStamp {
  float fTime;
  bool IsSet() const { return fTime != -FLT_MAX; }
  float GetElapsedTime() const { return AITimer_fTimer - fTime; }
  void SetNow() { fTime = AITimer_fTimer; }
};

class Actor {
  char formAndComponents[0xe0];
  ActorBase *objectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  void GetFactions(FactionArray &out) {
    ActorBase *base = objectReference;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes)
      FactionUtil_IntegrateFactionArrays(out, base->FactionsA, changes->FactionChangesA);
    else
      FactionUtil_CopyFactionArray(out, base->FactionsA);
  }
  char actorState[0x330 - 0x108];
  TESFaction *pVendorFaction;
  char actorState2[0x3a4 - 0x338];
  AITimeStamp fCalculateVendorFactionTimer;

public:
  void CalculateCurrentVendorFaction();
};

// src: PC_PDB_2019 0x140d7ef90
void Actor::CalculateCurrentVendorFaction() {
  if (fCalculateVendorFactionTimer.IsSet() &&
      fCalculateVendorFactionTimer.GetElapsedTime() < 20.0f)
    return;
  if (pVendorFaction && ValidateVendorFaction(*this, pVendorFaction))
    return;
  fCalculateVendorFactionTimer.SetNow();
  pVendorFaction = 0;
  FactionArray myfactionsA;
  GetFactions(myfactionsA);
  for (TESFaction *f : myfactionsA) {
    if (ValidateVendorFaction(*this, f)) {
      pVendorFaction = f;
      if (pVendorFaction)
        break;
    }
  }
}
}   // namespace ns_Actor_CalculateCurrentVendorFaction

// @f4 0x140d86930  game/ai/Actor.cpp:5296
namespace ns_Actor_GetSneakHeight {
struct ResponseKey
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
};

struct Process
{
    Process* QChild() const { return *(Process* const*)(this + 0x58); }
};

extern "C" float Actor_GetHeight(void*);
float Actor_CalculateCachedEyeLevel(__int64);
float AIProcess_GetStanceHeight(__int64, __int64);

float Actor_GetSneakHeight(__int64 self, bool abEyeLevel)
{
    if (abEyeLevel)
    {
        ResponseKey key;
        key.a = 1;
        key.b = 0;
        key.c = 0;
        float eye;
        Process* proc = *(Process* *)&((fields::Actor *)self)->pCurrentProcess;
        Process* child = proc ? proc->QChild() : NULL;
        if (child != 0)
        {
            uint32_t flags = *(uint32_t*)(child + 0x2c);
            uint32_t shifted = flags >> 9;
            uint8_t inv = (uint8_t)(~(uint8_t)shifted);
            if ((uint8_t)(inv & 1) == 0)
            {
                eye = *(float*)(child + 0x14);
                goto haveEye;
            }
        }
        eye = Actor_CalculateCachedEyeLevel(self);
    haveEye:
        float height = Actor_GetHeight((void*)self);
        __int64 combat = *(__int64 *)&((fields::Actor *)self)->pCurrentProcess;
        float diff = height - eye;
        float value = 0.0f;
        if (combat != 0)
            value = AIProcess_GetStanceHeight(combat, (__int64)&key);
        if (value == 0.0f)
            value = Actor_GetHeight((void*)self);
        return value - diff;
    }
    ResponseKey key2;
    key2.a = 1;
    key2.b = 0;
    key2.c = 0;
    float value = 0.0f;
    __int64 sneak = *(__int64 *)&((fields::Actor *)self)->pCurrentProcess;
    if (sneak != 0)
        value = AIProcess_GetStanceHeight(sneak, (__int64)&key2);
    if (value == 0.0f)
        value = Actor_GetHeight((void*)self);
    return value;
}
}   // namespace ns_Actor_GetSneakHeight

// @f4 0x140d86a10  game/ai/Actor.cpp:5303
namespace ns_Actor_GetCurrentHeight {
// addr: 0x140d86a10
// src: PC_PDB_2019 0x140d86a10
// src: public symbol name, PC_PDB_2019 0x140d86a10

// The key the response table is searched with.
struct ResponseKey
{
    unsigned char m_stance;  // 0x00
    unsigned char m_field1;  // 0x01
    unsigned char m_field2;  // 0x02
};

struct ResponseTableHolder;

// A scene node of the actor's skeleton; only the world height at 0xa8 is read here.
class NiNode
{
public:
    unsigned char Reserved[0xa8]; // 0x00
    float m_unkA8;                // 0xa8
};

NiNode* AIProcess_GetHeadNode(void* pProcess);
float ReadOptionalFloatAt8Offset3A0(const float* const* pProcess);
float AIProcess_GetStanceHeight(ResponseTableHolder* pHolder, const ResponseKey* pKey);

// The animation state object embedded at 0x48 in the actor. It answers identifier queries and
// hands the answer back through a flag.
class IAnimationGraphManagerHolder
{
public:
    virtual void Reserved00();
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
    virtual void Reserved16();
    virtual void QueryFlag(int id, bool& result) const; // 0x88
};

// Asks the animation state one identifier query and returns its flag.
inline bool QueryAnimationFlag(const IAnimationGraphManagerHolder& animation, int id)
{
    bool result = false;
    animation.QueryFlag(id, result);
    return result;
}

// The reference part of the actor, up to the state sub-object.
class ActorBase
{
public:
    virtual ~ActorBase();
    unsigned char InitializeAnimationGraphVariables[0x40];   // 0x08
    IAnimationGraphManagerHolder m_animation;  // 0x48
    unsigned char Reserved50[0x88];   // 0x50
    float m_unkD8;                    // 0xd8
    unsigned char ReservedDC[0x4c];   // 0xdc
};

// The actor's state sub-object (at 0x128 in the actor) with its packed state word.
class ActorState
{
public:
    virtual ~ActorState();
    unsigned int m_moveFlags;   // 0x08
    unsigned int m_stateFlags;  // 0x0c

    int GetSitSleepState() const { return (int)((m_stateFlags >> 14) & 0xf); }
    int GetKnockState() const { return (int)((m_stateFlags >> 11) & 7); }
    bool IsSitSleep() const { return GetSitSleepState() == 6 || GetSitSleepState() == 8; }
};

class Actor : public ActorBase, public ActorState
{
public:
    unsigned char Reserved138[0x1c8];   // 0x138
    ResponseTableHolder* pCurrentProcess; // 0x300

    float GetHeight() const; // 0x140d866a0
    float GetCurrentHeight() const;
};

// The height the actor currently occupies: the response table's value for the current stance,
// or the plain height when the table has none, raised to the node height when that is larger.
float Actor::GetCurrentHeight() const
{
    NiNode* pTorso = pCurrentProcess ? AIProcess_GetHeadNode(pCurrentProcess) : NULL;
    float height = pTorso ? ReadOptionalFloatAt8Offset3A0((const float* const*)pCurrentProcess) + (pTorso->m_unkA8 - m_unkD8) : 0.0f;

    int stance = GetKnockState();
    int bState = IsSitSleep();
    bool bQuery = (stance >= 2 && stance <= 5) ? QueryAnimationFlag(m_animation, 0x22) : false;

    ResponseKey key;
    key.m_stance = (unsigned char)stance;
    key.m_field1 = (unsigned char)bState;
    key.m_field2 = bQuery;
    float value = pCurrentProcess ? AIProcess_GetStanceHeight(pCurrentProcess, &key) : 0.0f;
    if (value == 0.0f)
        value = GetHeight();

    if (value > height)
        return value;
    return height;
}
}   // namespace ns_Actor_GetCurrentHeight

// @f4 0x140d86b20  game/ai/Actor.cpp:5313
namespace ns_Actor_GetCurrentEyeLevel {
class CachedValues {
public:
    char pad00[0x14];
    float fCachedEyeLevel;
    char pad18[0x2c - 0x18];
    unsigned int iFlags;
    bool QEyeLevelStale() const { return !((iFlags >> 9) & 1); }
};

class AIProcess {
public:
    CachedValues* QCachedValues() const { return pCachedValues; }
    char pad00[0x58];
    CachedValues* pCachedValues;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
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
    virtual void Slot16();
    // vtable slot 17 (+0x88): called on IAnimationGraphManagerHolder subobject (+0x48) with (0x22, bool&)
    virtual bool GetGraphVariableImpl(unsigned int auiAnimGraphVarID, bool& arOut) const;
};

class ActorStance {
public:
    unsigned char eStance;
    unsigned char eSubStance;
    bool bMirrored;
    ActorStance(unsigned int aStance, unsigned int aSubStance, bool abMirrored)
        : eStance(static_cast<unsigned char>(aStance)),
          eSubStance(static_cast<unsigned char>(aSubStance)),
          bMirrored(abMirrored)
    {
    }
};

class ActorState : public IMovementState {
public:
    unsigned int nMoveBits;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;

    bool IsAiming() const { return nGunState == 6 || nGunState == 8; }
    unsigned int GetStance() const { return nStance; }
};

class TESObjectREFRBases : public TESForm {
public:
    char pad20[0x48 - sizeof(TESForm)];
};

class TESObjectREFR : public TESObjectREFRBases, public IAnimationGraphManagerHolder {
public:
    char pad50[0x128 - 0x50];
};

extern float AIProcess_GetStanceHeight(const AIProcess* apProcess, const ActorStance& arStance);

class Actor : public TESObjectREFR, public ActorState {
public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;

    virtual float GetCurrentEyeLevel() const;
    float CalculateCachedEyeLevel() const;
    float GetHeight() const;

    bool GetGraphBool(unsigned int auiAnimGraphVarID) const
    {
        bool bValue = false;
        GetGraphVariableImpl(auiAnimGraphVarID, bValue);
        return bValue;
    }

    ActorStance GetFullStance() const
    {
        unsigned int uiStance = GetStance();
        unsigned int uiAim = IsAiming();
        bool bMirrored = (uiStance - 2 <= 3u) ? GetGraphBool(0x22) : false;
        return ActorStance(uiStance, uiAim, bMirrored);
    }

    float GetStanceHeight(const ActorStance& arStance) const
    {
        if (pCurrentProcess) {
            float fHeight = AIProcess_GetStanceHeight(pCurrentProcess, arStance);
            if (fHeight != 0.0f)
                return fHeight;
        }
        return GetHeight();
    }

    float GetCachedEyeLevel() const
    {
        CachedValues* pCachedValues = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
        if (pCachedValues && !pCachedValues->QEyeLevelStale())
            return pCachedValues->fCachedEyeLevel;
        return CalculateCachedEyeLevel();
    }

    float GetStanceEyeLevel(const ActorStance& arStance) const
    {
        float fEyeLevel = GetCachedEyeLevel();
        float fDelta = GetHeight() - fEyeLevel;
        return GetStanceHeight(arStance) - fDelta;
    }
};

// src: PC_PDB_2019 0x140d86b20
float Actor::GetCurrentEyeLevel() const
{
    return GetStanceEyeLevel(GetFullStance());
}
}   // namespace ns_Actor_GetCurrentEyeLevel

// @f4 0x140d86c30  game/ai/Actor.cpp:5321
namespace ns_Actor_GetStanceHeight {
struct ResponseTableHolder;

float AIProcess_GetStanceHeight(ResponseTableHolder* holder);
void Actor_GetHeight(void* actor);

struct CombatActor
{
    uint8_t unk000[0x300];
    ResponseTableHolder* responseTable;
};

void Actor_GetStanceHeight(CombatActor* actor)
{
    if (actor->responseTable != 0)
    {
        if (AIProcess_GetStanceHeight(actor->responseTable) != 0.0f)
            return;
    }
    Actor_GetHeight(actor);
}
}   // namespace ns_Actor_GetStanceHeight

// @f4 0x140d86c70  game/ai/Actor.cpp:5329
namespace ns_Actor_GetStanceHeights {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with 24 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacity;
    union {
        void* data;
        float local[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<float, 6>.  src: PC_PDB_2019 0x140d86c70 (parameter type)
struct Unknown_Heights {
    float* Data()
    {
        float* items;
        if (allocator.capacity & 0x80000000) {
            items = allocator.local;
        } else {
            items = static_cast<float*>(allocator.data);
        }
        return items;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(float value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(float));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (&Data()[index]) float(value);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;
};

struct ResponseTableHolder;

// The key of a combat response: its type split in two bytes and a third byte.
struct ResponseKey {
    explicit ResponseKey(uint32_t type) : typeLow(static_cast<uint8_t>(type)), typeHigh(static_cast<uint8_t>(type >> 8)), unk02(0) {}

    uint8_t typeLow;
    uint8_t typeHigh;
    uint8_t unk02;
};

float GetCombatResponseValue(ResponseTableHolder* apHolder, const ResponseKey* apKey);

// A BSTArray of event sinks.
struct Unknown_SinkArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
struct Unknown_EventSource {
    BSSpinLock lock;
    Unknown_SinkArray sinks;
    Unknown_SinkArray pendingRegisters;
    Unknown_SinkArray pendingUnregisters;
    int8_t notifying;
};

// The reference part of an actor (272 bytes).  src: PC_PDB_2019 (TESObjectREFR size)
struct Unknown_Reference {
    void* vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

// The magic target part of an actor.  src: PC_PDB_2019 (MagicTarget, 24 bytes)
struct Unknown_MagicTarget {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

// The actor state part of an actor.  src: PC_PDB_2019 (ActorState, 16 bytes)
struct Unknown_ActorState {
    void* vtable;
    uint32_t uiFlags1;
    uint32_t uiFlags2;
};


// A character.  src: PC_PDB_2019 (Actor layout)
class Actor {
public:
    float GetHeight() const;
    void GetStanceHeights(Unknown_Heights& arHeightArray) const;

    Unknown_Reference reference;
    Unknown_MagicTarget magicTarget;
    Unknown_ActorState actorState;
    void* movementDataChangedSink;
    void* transformDeltaSink;
    void* subGraphActivationSink;
    void* characterMoveFinishSink;
    void* nonSupportContactSink;
    void* characterStateChangeSink;
    void* postAnimationChannelUpdateFunctor;
    Unknown_EventSource movementMessageUpdateRequests;
    Unknown_EventSource perkValueChanged;
    Unknown_EventSource perkEntryUpdated;
    Unknown_EventSource actorCPM;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    void* pEditorLocForm;
    void* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Fills the array with the actor's height in each of the six stances: the combat response value of the stance, or
// the actor's height when there is none.  src: PC_PDB_2019 0x140d86c70
void Actor::GetStanceHeights(Unknown_Heights& arHeightArray) const
{
    arHeightArray.Clear();
    for (uint32_t i = 0; i < 6; ++i) {
        ResponseKey key(i);
        float height = 0.0f;
        if (pCurrentProcess) {
            height = GetCombatResponseValue(reinterpret_cast<ResponseTableHolder*>(pCurrentProcess), &key);
        }
        if (height == 0.0f) {
            height = GetHeight();
        }
        arHeightArray.Add(height);
    }
}
}   // namespace ns_Actor_GetStanceHeights

// @f4 0x140d86da0  game/ai/Actor.cpp:5340
namespace ns_Actor_GetStanceEyeLevel {
struct Process {
    Process* QInner() const { return *(Process* const*)(this + 0x58); }
};

float Actor_GetHeight(__int64);
float Actor_CalculateCachedEyeLevel(__int64, __int64, __int64);
float AIProcess_GetStanceHeight(__int64, __int64);

float Actor_GetStanceEyeLevel(__int64 self, __int64 arStance)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    float v1011;
    float calculateCachedEyeLevel;
    __int64 v1025;
    float height;
    __int64 v1039;
    float v1040;
    float v1041;
    __int64 v1042;
    float v1050;
    float v1056;
    __int64 v1057;
    float v1072;
    unsigned char t3;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 768));
    v1006 = (__int64)((__int64)(arStance));
    v1007 = (__int64)((__int64)(self));
    v1005 = (__int64)(v1005 != (__int64)0 ? ((Process*)v1005)->QInner() : NULL);
    if (v1005 != (__int64)0) {
        v1008 = (unsigned int)(*(int*)((char*)(v1005) + 44));
        v1009 = (unsigned int)(v1008 >> (unsigned char)9);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t3 = (unsigned char)(v1010 & (unsigned char)1);
        if (t3 == (unsigned char)0) {
            v1011 = (float)(*(float*)((char*)(v1005) + 20));
            goto LocalL;
        }
    }
    calculateCachedEyeLevel = (float)Actor_CalculateCachedEyeLevel((__int64)((__int64)(self)), (__int64)((__int64)(arStance)), (__int64)(v1005));
    v1011 = (float)(calculateCachedEyeLevel);
    LocalL:;
    v1025 = (__int64)(v1007);
    height = (float)Actor_GetHeight((__int64)(v1025));
    v1039 = (__int64)(*(__int64*)((char*)(v1007) + 768));
    v1040 = (float)(height);
    v1041 = (float)(v1040 - v1011);
    if (v1039 != (__int64)0) {
        v1042 = (__int64)(v1006);
        v1050 = (float)AIProcess_GetStanceHeight((__int64)(v1039), (__int64)(v1042));
        v1056 = (float)((float)0);
        if (v1050 != v1056) goto LCopy;
    }
    v1057 = (__int64)(v1007);
    v1050 = (float)Actor_GetHeight((__int64)(v1057));
    LCopy:;
    v1072 = (float)(v1050 - v1041);
    return (float)(v1072);
}
}   // namespace ns_Actor_GetStanceEyeLevel

// @f4 0x140d86e40  game/ai/Actor.cpp:5350
namespace ns_Actor_GetStanceLookingHeight {
extern "C" float Actor_GetStanceLocationHeight(void* self, int a, void* key);
extern "C" float AIProcess_GetStanceHeight(void* holder, void* key);
extern "C" float Actor_GetHeight(void* self);
extern "C" float fActorLookingHeightMult_uValue_str;

struct Actor {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" float Actor_GetStanceLookingHeight(Actor* self, void* arStance)
{
    float result = Actor_GetStanceLocationHeight(self, STANCE_LOCATION_DIRECT_AT, arStance);
    if (!(result > 0.0f)) {
        void* holder = self->unk300;
        if (holder != nullptr) {
            result = AIProcess_GetStanceHeight(holder, arStance);
            if (result == 0.0f) {
                result = Actor_GetHeight(self);
            }
        } else {
            result = Actor_GetHeight(self);
        }
        result = result * fActorLookingHeightMult_uValue_str;
    }
    return result;
}
}   // namespace ns_Actor_GetStanceLookingHeight

// @f4 0x140d86f30  game/ai/Actor.cpp:5384
namespace ns_Actor_IsPointDeepUnderWater {

extern "C" float TESObjectREFR_GetRelevantWaterHeight();
extern "C" void TESObjectCELL_GetWaterHeight(void*, void*, float*);
extern "C" float Actor_GetHeight(void*);

extern "C" float Actor_IsPointDeepUnderWater(void* self, NiPoint3* range, void* apCell)
{
    float value = 0.0f;
    if (apCell != nullptr)
    {
        TESObjectCELL_GetWaterHeight(apCell, range, &value);
    }
    else
    {
        value = TESObjectREFR_GetRelevantWaterHeight();
    }
    if (value > range->z)
    {
        float span = Actor_GetHeight(self);
        if (span == 0.0f)
        {
            return 0.0f;
        }
        return (value - range->z) / span;
    }
    return 0.0f;
}
}   // namespace ns_Actor_IsPointDeepUnderWater

// @f4 0x140d872f0  game/ai/Actor.cpp:14416
namespace ns_Actor_GetNormalizedSpeedFromMoveMode {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    void Free()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    void Release()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void GetGraphSpeedForRequestedSpeedAndDirectionImpl();
    virtual bool GetOptimalSpeeds(float afDefault, BSScrapArray<float>& arSpeeds) const;

    uint32_t uiRefCount;
};


namespace AnimationSystemUtils
{
    bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& arContour);
}


class ActorState : public IMovementState
{
protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;

public:
    bool IsRunning() const { return DoGetMoveModeBits(0x2000); }
    bool IsWalking() const { return DoGetMoveModeBits(0x1000); }
    bool IsSprinting() const { return DoGetMoveModeBits(0x80); }

    uint64_t unk08;
};

class TESRace
{
public:
    bool UseSpeedContours() const { return (uiFlags >> 17) & 1; }

    uint8_t unk000[0x1d8];
    uint32_t uiFlags;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unk008[0x40];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t unk050[0xd8];
};

class Actor;

namespace BGSAnimationSystemUtils
{
    bool UseSpeedContoursForMovementCalculations(const Actor& arActor);
}

class Actor : public TESObjectREFR, public ActorState
{
public:
    float GetNormalizedSpeedFromMoveMode(bool abForceFast, bool abForceSlow) const;

    uint8_t unk138[0x2e0];
    TESRace* pRace;
};

extern SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun;
extern SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun;
extern uint32_t uiMaxExpectedOptimalSpeedsSC;

// src: PC_PDB_2019 0x140d872f0
float Actor::GetNormalizedSpeedFromMoveMode(bool abForceFast, bool abForceSlow) const
{
    float fresult = 0.0f;
    if (abForceFast)
        return 2.0f;
    if (abForceSlow)
        return 1.0f;

    if (pRace && pRace->UseSpeedContours() && (IsRunning() || IsWalking()))
    {
        BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> spcontour;
        if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(*this) && AnimationSystemUtils::GetActiveContourFromHolder(AnimGraphHolder, spcontour))
        {
            BSScrapArray<float> optimalSpeedA(uiMaxExpectedOptimalSpeedsSC);
            if (spcontour->GetOptimalSpeeds(0.0f, optimalSpeedA) && optimalSpeedA.QSize() == 4)
            {
                if (IsRunning())
                    fresult = NormalizeSpeed(optimalSpeedA[1]);
                else if (IsWalking())
                    fresult = NormalizeSpeed(optimalSpeedA[2]);
            }
            optimalSpeedA.Free();
        }
        spcontour.Release();
        if (fresult != 0.0f)
            return fresult;
    }

    if (IsSprinting())
        return 2.0f;
    if (IsWalking())
        return fJogInterpolationBetweenWalkAndRun.uValue.f + 1.0f;
    if (IsRunning())
        return fFastWalkInterpolationBetweenWalkAndRun.uValue.f + 1.0f;
    return 1.0f;
}
}   // namespace ns_Actor_GetNormalizedSpeedFromMoveMode

// @f4 0x140d87570  game/ai/Actor.cpp:14466
namespace ns_Actor_GetNormalizedAcceleration {
extern float real_3f800000;

struct TESRace
{
    uint8_t unknown000[0x1a4];
    float Data_fAccelerate;
};

struct Actor
{
    uint8_t unknown000[0x418];
    TESRace* pRace;
    float GetNormalizedAcceleration();
};

float Actor::GetNormalizedAcceleration()
{
    float result = real_3f800000;
    TESRace* target = pRace;
    if (target != nullptr)
    {
        if (target->Data_fAccelerate != 0.0f)
        {
            result = result / target->Data_fAccelerate;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetNormalizedAcceleration

// @f4 0x140d875a0  game/ai/Actor.cpp:14478
namespace ns_Actor_GetNormalizedDeceleration {
struct TESRace
{
    uint8_t unknown000[0x1a8];
    float Data_fDecelerate;
};

struct Actor
{
    uint8_t unknown000[0x418];
    TESRace* pRace;
    float GetNormalizedDeceleration();
};

extern float real_3f800000;

float Actor::GetNormalizedDeceleration()
{
    float result = real_3f800000;
    TESRace* child = pRace;
    if (child != nullptr && child->Data_fDecelerate != 0.0f)
    {
        result /= child->Data_fDecelerate;
    }
    return result;
}
}   // namespace ns_Actor_GetNormalizedDeceleration

// @f4 0x140d875d0  game/ai/Actor.cpp:14490
namespace ns_Actor_GetNormalizedAngleAcceleration {
struct TESRace
{
    uint8_t unknown000[0x1d0];
    float Data_fAngleAccelerate;
};

struct Actor
{
    uint8_t unknown000[0x418];
    TESRace* unknown418;
    float GetNormalizedAngleAcceleration();
};

extern float real_3f800000;

float Actor::GetNormalizedAngleAcceleration()
{
    float result = real_3f800000;
    TESRace* value = unknown418;
    if (value != NULL)
    {
        float divisor = value->Data_fAngleAccelerate;
        if (divisor != 0.0f)
        {
            result = result / divisor;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetNormalizedAngleAcceleration

// @f4 0x140d888c0  game/ai/Actor.cpp:11797
namespace ns_Actor_ShouldTalkTo {
enum FALLOUT_BEHAVIORS { kTalk = 1 };
enum SIT_SLEEP_STATE { kNormal = 0, kSitting = 3 };

class ActorState
{
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->getSitSleepState(this); }

private:
    struct VTable
    {
        void* precedingMethods[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const VTable* vtable;
    uint32_t stateFlags[2];
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cellFlags & kInterior) != 0; }

private:
    enum { kInterior = 1 };
    char precedingFlags[0x40];
    uint8_t cellFlags;
};

class TESObjectREFR
{
public:
    TESObjectCELL* GetParentCell() const { return parentCell; }
    float GetPositionZ() const { return position.z; }

private:
    char precedingParentCell[0xb8];
    TESObjectCELL* parentCell;
    char precedingPosition[0xd0 - 0xc0];
    NiPoint3 position;
    char followingPosition[0x110 - 0xdc];
};

class TESPackage
{
public:
    bool IsInterruptPackage();
    bool IsDialoguePackage() const { return packageType == kDialogue; }

private:
    enum { kDialogue = 0x1c };
    char precedingPackageType[0x24];
    uint8_t packageType;
};

class AIProcess
{
public:
    bool GetGreetingFlag() const;
    float GetAwarePlayerTimer() const;

    TESPackage* GetProcessPackage() const { return currentPackage; }

private:
    char precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldTalkTo(TESObjectREFR* target);
    bool ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS behavior);

private:
    bool AllowsConversation() const { return (uiFlags >> 13 & 1) != 0; }

    char precedingActorState[0x128 - 0x110];
    ActorState actorState;
    char precedingCurrentProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    char precedingFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140d888c0
bool Actor::ShouldTalkTo(TESObjectREFR* apRef)
{
    bool shouldTalk = false;
    if (pCurrentProcess && AllowsConversation() && !pCurrentProcess->GetGreetingFlag()) {
        TESObjectCELL* cell = GetParentCell();
        if (cell && !(cell->IsInterior() && fabsf(GetPositionZ() - apRef->GetPositionZ()) >= 90.0f)) {
            TESPackage* package = pCurrentProcess->GetProcessPackage();
            if (package && !ShouldSkipFallOutBehavior(kTalk)) {
                const SIT_SLEEP_STATE state = actorState.GetSitSleepState();
                if ((state == kSitting || state == kNormal) &&
                    (package->IsDialoguePackage() || !package->IsInterruptPackage()) &&
                    !(pCurrentProcess->GetAwarePlayerTimer() > 0.0f))
                    shouldTalk = true;
            }
        }
    }
    return shouldTalk;
}
}   // namespace ns_Actor_ShouldTalkTo

// @f4 0x140d89730  game/ai/Actor.cpp:24912
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_GetEyeHeading {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (TESRace: only the head-forward axis word this function reads is known)
class TESRace
{
public:
    unsigned char unk000[0x1d8];
    unsigned int uiHeadAxisFlags;   // 0x1d8: bits 5-6 select the head's forward axis (0 = x, 1 = y, 2 = z, 3 = none)
};

NiAVObject* AIProcess_GetHeadNode(AIProcess* apProcess);   // src: PC_PDB_2019 (AIProcess::GetTorsoNode)

// src: PC_PDB_2019 (Actor: the members this function uses at their offsets; the virtual is the target)
class Actor
{
public:
    virtual float GetEyeHeading() const;

    TESRace* GetRace() const { return pRace; }
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    // Q14: the aim heading never reads this function's frame, so the failing checks tail-call it
    __declspec(noalias) float GetAimHeading() const;

    unsigned char unk008[0x2f8];
    AIProcess* pCurrentProcess;   // 0x300
    unsigned char unk308[0x110];
    TESRace* pRace;   // 0x418
};

// src: PC_PDB_2019 0x140d89730
float Actor::GetEyeHeading() const
{
    NiPoint3 eyeVector;
    NiPoint3 headForwardVector;
    // Q14: the node never aliases this function's frame, so the scheduler may store eyeVector.x before the
    // later matrix loads; without __restrict the store waits for the last load through the node
    NiAVObject* __restrict pHeadNode;
    int iEyeAxis;
    float fHeading = 0.0f;
    if (GetCurrentProcess())
    {
        pHeadNode = AIProcess_GetHeadNode(GetCurrentProcess());
        if (pHeadNode)
        {
            iEyeAxis = (GetRace()->uiHeadAxisFlags >> 5) & 3;
            if (iEyeAxis != 3)
            {
                headForwardVector = NiPoint3::ZERO;
                (&headForwardVector.x)[iEyeAxis] = 1.0f;
                eyeVector = pHeadNode->m_kWorld.m_Rotate * headForwardVector;
                if (eyeVector.x != 0.0f || eyeVector.y != 0.0f)
                {
                    fHeading = eyeVector.GetZAngleFromVector();
                }
            }
            else
            {
                fHeading = GetAimHeading();
            }
        }
        else
        {
            fHeading = GetAimHeading();
        }
    }
    else
    {
        fHeading = GetAimHeading();
    }
    return fHeading;
}
}   // namespace ns_Actor_GetEyeHeading
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140d97b90  game/ai/Actor.cpp:5614
namespace ns_Actor_GetFlyWalkSpeed {
extern "C" bool Actor_IsOnMount(void* self);
extern "C" float Actor_CalcEquippedWeight(void* self);
extern "C" float GamePlayFormulas_GetActorFlyWalkSpeed(void* self, float a, int b);
extern "C" float TESObjectREFR_GetScale(void* self);

struct Actor {
    uint8_t unk00[0x58];
    uint8_t unk58[0x354];
    float unk3ac;
};

extern "C" float Actor_GetFlyWalkSpeed(Actor* self)
{
    float xmm1;
    if (Actor_IsOnMount(self)) {
        xmm1 = 0.0f;
    } else {
        xmm1 = self->unk3ac;
        if (xmm1 < 0.0f) {
            xmm1 = Actor_CalcEquippedWeight(self);
        }
    }
    void* rcx;
    if (self != nullptr) {
        rcx = &self->unk58;
    } else {
        rcx = nullptr;
    }
    float xmm6 = GamePlayFormulas_GetActorFlyWalkSpeed(rcx, xmm1, 0);
    float xmm0 = TESObjectREFR_GetScale(self);
    return xmm0 * xmm6;
}
}   // namespace ns_Actor_GetFlyWalkSpeed

// @f4 0x140d97c00  game/ai/Actor.cpp:5635
namespace ns_Actor_GetFlyRunSpeed {
extern "C" bool Actor_IsOnMount(void* self);
extern "C" float Actor_CalcEquippedWeight(void* self);
extern "C" float GamePlayFormulas_GetActorFlyRunSpeed(void* self, float a, uint32_t b, uint8_t c);
extern "C" float TESObjectREFR_GetScale(void* self);

struct Actor {
    uint8_t unk00[0x58];
    uint8_t unk58[0x354];
    float unk_3ac;
    uint8_t unk_3b0[0x128];
};

extern "C" float Actor_GetFlyRunSpeed(Actor* self)
{
    float xmm6;
    if (Actor_IsOnMount(self)) {
        xmm6 = 0.0f;
    } else {
        xmm6 = self->unk_3ac;
        if (xmm6 < 0.0f) {
            xmm6 = Actor_CalcEquippedWeight(self);
        }
    }
    void* rdi;
    if (self != nullptr) {
        rdi = reinterpret_cast<uint8_t*>(self) + 0x58;
    } else {
        rdi = nullptr;
    }
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x128);
    uint8_t al = reinterpret_cast<uint8_t(*)(void*)>(vtbl[0x1f])(reinterpret_cast<uint8_t*>(self) + 0x128);
    float r = GamePlayFormulas_GetActorFlyRunSpeed(rdi, xmm6, 0, al);
    float s = TESObjectREFR_GetScale(self);
    return s * r;
}
}   // namespace ns_Actor_GetFlyRunSpeed

// @f4 0x140d97f00  game/ai/Actor.cpp:5555
namespace ns_Actor_ModifyMoveModeForFollow {
extern "C" float AiFormulas_GetFollowRadiusWalk(float x);
extern "C" float AiFormulas_GetFollowRadiusMatchSpeed(float x);
extern "C" uint16_t ActorState_DoGetMoveMode(void* self);
extern "C" bool Actor_CanRun(void* self);
extern "C" bool Actor_IsSneaking(void* self);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Actor {
    uint8_t unk00[0x128];
};

extern "C" uint32_t Actor_ModifyMoveModeForFollow(Actor* self, Actor* arLeader, uint32_t emovemode, float afbaseRadius, float afDistToTargetSq)
{
    float s = AiFormulas_GetFollowRadiusWalk(afbaseRadius);
    float c = AiFormulas_GetFollowRadiusMatchSpeed(afbaseRadius);
    uint16_t mask = ActorState_DoGetMoveMode(&arLeader->unk00[0x128]);
    float sq = s * s;
    if (afDistToTargetSq < sq) {
        emovemode = (emovemode & ~0x80U) | 0x40U;
    } else if (Actor_CanRun(self)) {
        if (Actor_IsSneaking(arLeader)) {
            if ((mask & 0x40) == 0) {
                emovemode = (emovemode & ~0x40U) | 0x80U;
                return emovemode;
            }
        }
        float csq = c * c;
        if (afDistToTargetSq > csq) {
            emovemode = (emovemode & ~0x40U) | 0x80U;
        } else if (arLeader == TESObjectREFR_pPlayerRefr && (emovemode & 0x400U) != 0) {
            emovemode = (emovemode & ~0x40U) | 0x80U;
        }
    }
    return emovemode;
}
}   // namespace ns_Actor_ModifyMoveModeForFollow

// @f4 0x140d984d0  game/ai/Actor.cpp:28250
namespace ns_Actor_SetBanking {
// The default value.  src: reasoned name
extern "C" float real_42b40000;

// The scale.  src: reasoned name
extern "C" float DEG_TO_RAD_Actor;

// The sign mask used to negate.  src: reasoned name
extern "C" unsigned int xmm_80000000800000008000000080000000[4];

// The sub-object.  src: reasoned name
struct TESRace
{
    char pad000[0x274];
    float Data_fMaxRoll;   // 0x274
};

// The owner.  src: reasoned name
struct Actor
{
    char pad000[0x418];
    TESRace* m_p418;   // 0x418
    float SetBanking(float x);
};

// Applies the value.  src: reasoned name
extern "C" float TESObjectREFR_SetAngleOnReferenceY(Actor* self, float a2);

// Clamps the input to the scaled range and applies it.
// src: reasoned name
float Actor::SetBanking(float afAngle)
{
    float v;
    if (m_p418 != NULL)
        v = m_p418->Data_fMaxRoll;
    else
        v = real_42b40000;
    v *= DEG_TO_RAD_Actor;

    float lo = -v;
    if (afAngle > v)
        afAngle = v;
    else if (afAngle < lo)
        afAngle = lo;

    return TESObjectREFR_SetAngleOnReferenceY(this, afAngle);
}
}   // namespace ns_Actor_SetBanking

// @f4 0x140d98520  game/ai/Actor.cpp:28264
namespace ns_Actor_ModBanking {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float real_42b40000;
extern float DEG_TO_RAD_Actor;

class TESObjectREFR
{
public:
    void SetAngleOnReferenceY(float angle);
};

struct Object
{
    uint8_t unknown000[0x274];
    float unknown274;
};

class Actor : public TESObjectREFR
{
public:
    void ModBanking(float angle);

    uint8_t unknown000[0xc4];
    float unknown0c4;
    uint8_t unknown0c8[0x350];
    Object* unknown418;
};

void Actor::ModBanking(float afModAngleC)
{
    Object* object = unknown418;
    afModAngleC += unknown0c4;
    float limit;
    if (object)
        limit = object->unknown274;
    else
        limit = real_42b40000;
    limit *= DEG_TO_RAD_Actor;
    float negLimit = -limit;
    if (afModAngleC > limit)
        afModAngleC = limit;
    else if (afModAngleC < negLimit)
        afModAngleC = negLimit;
    SetAngleOnReferenceY(afModAngleC);
}
}   // namespace ns_Actor_ModBanking

// @f4 0x140d9cc00  game/ai/Actor.cpp:22941
namespace ns_Actor_IsSkinnedToLimb {
class NiNode;
class BSGeometry;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

class NiObjectNET : public NiObject {
    const char* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};


class NiAVObject : public NiObjectNET {
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uint64_t userData;
    float fadeAmount;
    unsigned char lodState[4];

public:
    bool HasWorldBound() const
    {
        return 0.0f != worldBound.radius;
    }
    bool IsFadeNode() const { return (flags >> 14) & 1; }
};

template <class T> class NiPointer {
    T* object;

public:
    T* get() const { return object; }
};


template <class T, class Allocator> class NiTArray {
    T* data;
    uint16_t capacity, size, count, growBy;

public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return size; }
    const T& GetAt(unsigned int index) const { return data[index]; }
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject {
    NiTObjectArray<NiPointer<NiAVObject> > children;

public:
    unsigned int GetArrayCount() const { return children.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return children.GetAt(index).get(); }
};


class BSGeometry : public NiAVObject {
    struct SegmentDispatch {
        uintptr_t inheritedEntries[59];
        BSGeometrySegmentData* (*GetSegments)(BSGeometry*);
    };

public:
    BSGeometrySegmentData* GetSegments()
    {
        // The segment accessor follows the inherited scene and geometry virtuals.
        const SegmentDispatch* dispatch;
        memcpy(&dispatch, this, sizeof(dispatch));
        return dispatch->GetSegments(this);
    }
};

class Actor {
public:
    bool IsSkinnedToLimb(NiAVObject* object, unsigned char limb);
};

// src: PC_PDB_2019 0x140d9cc00
bool Actor::IsSkinnedToLimb(NiAVObject* apSkin, unsigned char acSegmentIndex)
{
    if (!apSkin)
        return false;

    if (BSGeometry* geometry = apSkin->AsGeometry()) {
        if (BSGeometrySegmentData* segments = geometry->GetSegments()) {
            bool skinned = false;
            if (segments->GetNumPrimitives(acSegmentIndex, 0xff))
                skinned = true;
            return skinned;
        }
    } else if (NiNode* node = apSkin->AsNode()) {
        if (node->HasWorldBound() && !(node->IsFadeNode() && node->AsFadeNode())) {
            for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
                if (IsSkinnedToLimb(node->GetAt(index), acSegmentIndex))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_IsSkinnedToLimb

// @f4 0x140da2650  game/ai/Actor.cpp:20844
namespace ns_Actor_IsAtPoint {
namespace hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0
    };
}

struct hknpCharacterContext
{
    hknpCharacterState::hknpCharacterStateType getState() const;
    char padding[0x60];
};

struct bhkCharacterController
{
    float GetRadius() const;
    char padding0[0x2a0];
    hknpCharacterContext context;
    unsigned char iFlags;
};

bhkCharacterController* AIProcess_GetCharController(AIProcess* pProcess);
float Actor_GetHeight(Actor* pActor);

extern float fHk2BSScaleSC_Actor;

// src: PC_PDB_2019 0x140da2650
bool Actor_IsAtPoint(Actor* pActor, const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight)
{
    bhkCharacterController* pCharController;
    AIProcess* pCurrentProcess = pActor->pCurrentProcess;
    if (pCurrentProcess != nullptr)
        pCharController = AIProcess_GetCharController(pCurrentProcess);
    else
        pCharController = nullptr;

    float fDeltaX;
    float fDeltaY;
    float fDeltaZ;
    NiPoint3A& kLocation = pActor->data.Location;
    fDeltaX = kLocation.x - aPoint.x;
    fDeltaY = kLocation.y - aPoint.y;
    fDeltaZ = kLocation.z - aPoint.z;

    if (!abAlwaysTestHeight && pCharController != nullptr && pCharController->context.getState() != hknpCharacterState::HK_CHARACTER_ON_GROUND)
    {
        fDeltaZ = 0.0f;
    }
    else
    {
        float fHeight = Actor_GetHeight(pActor);
        if (fHeight == 0.0f)
            fHeight = 128.0f;
        float fPointZ = aPoint.z;
        if (fPointZ > kLocation.z - 30.0f && fPointZ < kLocation.z + fHeight + 30.0f)
            fDeltaZ = 0.0f;
    }

    if (abExpandRadius)
    {
        float fExpandRadius = 32.0f;
        if (pCharController != nullptr)
        {
            float fCharRadius = pCharController->GetRadius();
            fExpandRadius = fHk2BSScaleSC_Actor * fCharRadius;
            if ((pCharController->iFlags & 1) != 0)
                fExpandRadius *= 2.0f;
            if (fExpandRadius < 32.0f)
                fExpandRadius = 32.0f;
        }
        afRadius += fExpandRadius;
    }

    float fDistanceSqr = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
    float fRadiusSqr = afRadius * afRadius;
    int iCompare = 0;
    if (fDistanceSqr < fRadiusSqr)
        iCompare = -1;
    else
        iCompare = fDistanceSqr > fRadiusSqr;
    return iCompare <= 0;
}
}   // namespace ns_Actor_IsAtPoint

// @f4 0x140da4150  game/ai/Actor.cpp:23195
namespace ns_Actor_CalculateCrimeGold {
class TESNPC;

namespace PackageNS {
    enum CRIME_TYPE {
        CRIME_NONE = -1,
        CRIME_STEAL = 0,
        CRIME_PICKPOCKET = 1,
        CRIME_TRESPASS = 2,
        CRIME_ATTACK = 3,
        CRIME_MURDER = 4,
        CRIME_ESCAPE = 5
    };
}




struct FACTION_CRIME_DATA_VALUES
{
    bool bArrest;                          // 0x0
    bool bAttackOnSight;                   // 0x1
    unsigned short usMurderCrimeGold;      // 0x2
    unsigned short usAssaultCrimeGold;     // 0x4
    unsigned short usTrespassCrimeGold;    // 0x6
    unsigned short usPickpocketCrimeGold;  // 0x8
    unsigned short usUnused;               // 0xa
    float fStealCrimeGoldMult;             // 0xc
    unsigned short usEscapeCrimeGold;      // 0x10
};

struct FACTION_CRIME_DATA
{
    TESObjectREFR * pFactionJailMarker;               // 0x0
    TESObjectREFR * pFactionWaitMarker;               // 0x8
    TESObjectREFR * pFactionStolenContainer;          // 0x10
    TESObjectREFR * pFactionPlayerInventoryContainer; // 0x18
    BGSListForm * pCrimeGroup;                        // 0x20
    BGSOutfit * pJailOutfit;                          // 0x28
    FACTION_CRIME_DATA_VALUES CrimeValues;            // 0x30
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    BSTHashMap<TESNPC const *, unsigned int, BSTDefaultScatterTable> * pCrimeGoldMap;   // 0x50
    FACTION_DATA Data;                                                                 // 0x58
    FACTION_CRIME_DATA CrimeData;                                                      // 0x60
};

class Actor
{
public:
    TESFaction * GetCrimeTrackingFaction() const;
    unsigned short CalculateCrimeGold(PackageNS::CRIME_TYPE eCrimeType, TESFaction * pFaction, unsigned int uiValue);
};

// src: PC_PDB_2019 0x140da4150
unsigned short Actor::CalculateCrimeGold(PackageNS::CRIME_TYPE aeType, TESFaction * apCrimeFaction, unsigned int aiValue)
{
    TESFaction * pCrimeFaction = apCrimeFaction;
    if (!pCrimeFaction) {
        pCrimeFaction = GetCrimeTrackingFaction();
    }
    unsigned short usGold = 0;
    if (pCrimeFaction) {
        const FACTION_CRIME_DATA_VALUES & values = pCrimeFaction->CrimeData.CrimeValues;
        switch (aeType) {
        case PackageNS::CRIME_STEAL: {
            float fMult = values.fStealCrimeGoldMult;
            float fGold = (float)aiValue * fMult;
            if (fGold < 1.0f && fMult != 0.0f) {
                usGold = 1;
            } else {
                usGold = (unsigned short)(unsigned int)fGold;
            }
            break;
        }
        case PackageNS::CRIME_PICKPOCKET:
            usGold = values.usPickpocketCrimeGold;
            break;
        case PackageNS::CRIME_ATTACK:
            usGold = values.usAssaultCrimeGold;
            break;
        case PackageNS::CRIME_MURDER:
            usGold = values.usMurderCrimeGold;
            break;
        case PackageNS::CRIME_TRESPASS:
            usGold = values.usTrespassCrimeGold;
            break;
        case PackageNS::CRIME_ESCAPE:
            usGold = values.usEscapeCrimeGold;
            break;
        }
    }
    return usGold;
}
}   // namespace ns_Actor_CalculateCrimeGold

// @f4 0x140da9af0  game/ai/Actor.cpp:16384
namespace ns_Actor_UpdateVoiceTimer {
// src: PC_PDB_2019 0x140da9af0
class Actor;
class PlayerCharacter;
class AIProcess;
class ExtraDataList;
class TESIdleForm;
enum ACTOR_SOUND_HANDLE { Voice };
enum TOPIC_INFO_RESULT_SCRIPT { EndResult = 1 };
struct Scene { char formData[0x28]; unsigned flags; };
struct Topic { char formData[0x32]; unsigned short subtype; };
class TESTopicInfo {
public:
    char formData[0x42]; unsigned char subtitleType, reserved; unsigned short flags;
    unsigned GetChallengeLevel() const;
    unsigned GetSuccessLevel() const;
};
struct Response { char data[0x10]; unsigned short flags; };
class DialogueItem {
public:
    char context[0x18]; TESTopicInfo* info; Topic* topic;
    char responseState[0x15]; bool finished, subtitleShown;
    bool HasNextResponse() const;
    void RunStartSceneOnEndResult();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
};
class AIProcess {
public:
    bool GetPickNewIdle() const;
    const BSSoundHandle& GetSoundHandle(ACTOR_SOUND_HANDLE) const;
    void SetSoundHandle(ACTOR_SOUND_HANDLE,const BSSoundHandle&);
    DialogueItem* GetGreetingInfo();
    const BSFixedStringCS& GetSubtitleItem() const;
    bool IsPlayingPCap() const;
    float GetTryTalkTimer();
    void SetTryTalkTimer(float);
    unsigned short GetTryTalkAmount();
    void SetTryTalkAmount(unsigned short);
    void ModHelloTimer(float);
};
class ExtraDataList {public: TESTopicInfo* GetExtraSayToTopicInfo();};
struct ActorTable { void* entries[0x2e0/8]; Scene* (*getScene)(Actor*); };
struct AnimGraph { struct Table {void* slots[17]; bool (*query)(AnimGraph*,unsigned,bool*);}; Table* table; };
struct ActorFlags {
    unsigned bits;
    bool test(unsigned bit) const { return ((unsigned char)(bits >> bit) & 1) != 0; }
    void set(unsigned bit) { bits |= 1u << bit; }
};
class Actor {
public:
    ActorTable* methods; char formData[12]; unsigned formID;
    char formFlags[2]; unsigned char formType; char refData[0x48-0x1b]; AnimGraph graph;
    char refComponents[0x100-0x50]; ExtraDataList* extra;
    char actorData[0x2d0-0x108]; ActorFlags voiceFlags;
    char runtimeState[0x300-0x2d4]; AIProcess* process;
    char timerData[0x38c-0x308]; float fVoiceTimer, fVoiceLengthTotal;
    char dialogueData[0x440-0x394]; unsigned dialogueFlags;
    char idleState[0x489-0x444]; unsigned char cSoundCallBackSet;
    void SetSoundCallback(char state);
    void UpdateVoiceTimer(bool force);
    bool PlayTalkIdle(TESIdleForm*, const char*);
    void RewardExperience(float,bool,TESObjectREFR*,TESObjectWEAP*);
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xb1c-0x490]; unsigned dialogueHandle;
    char challengeData[0xe01-0xb20]; unsigned char challengeFlags;
    TESTopicInfo* GetChallengeTestInfo() const;
};
struct SpeakerRef { char formData[0x20]; struct Ref {struct Table {void* destructor;void (*release)(Ref*);}; Table* table; volatile long count; void Drop() { if (!(_InterlockedDecrement(&count) & 1023)) table->release(this); }} handleRef; };
struct HandleEntry { unsigned flags, next; SpeakerRef::Ref* ref; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
struct SmartPtr {
    SpeakerRef* ptr;
    void assign(SpeakerRef* value) {
        SpeakerRef* old = ptr;
        if (old != value) {
            if (value) _InterlockedIncrement(&value->handleRef.count);
            ptr = value;
            if (old) old->handleRef.Drop();
        }
    }
};
inline bool ResolveHandle(const unsigned* handle, SmartPtr& out) {
    unsigned raw = *handle;
    if (raw) {
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[raw & 0x1fffff];
        out.assign(entry.ref ? reinterpret_cast<SpeakerRef*>(reinterpret_cast<char*>(entry.ref)-0x20) : 0);
        if ((raw & 0x3e00000) == (entry.flags & 0x3e00000) && (entry.flags & 0x4000000)) return out.ptr != 0;
    }
    out.assign(0);
    return false;
}
struct Conversation {char data[0x14]; unsigned speaker;};
extern Conversation* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern float appTimer_fDelta, fDialoguePaddedAudioSubtitlePercent_uValue_str, fAIPercentSpokenRunStartSceneEnd_uValue_str, fAIPercentSpokenRunEndResult_uValue_str, fAIPercentPCapSpokenRunEndResult_uValue_str, fAISpeechChallengeRewardDelay_uValue_str;
extern const char str_empty[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern BSSoundHandle BSSoundHandle_NullHandle;

extern bool BSSoundHandle_IsValid(const BSSoundHandle*);
extern void SubtitleManager_ShowSubtitle(SubtitleManager*,Actor*,const BSFixedStringCS&,TESTopicInfo*,bool);
extern void SubtitleManager_HideSubtitle(SubtitleManager*,Actor*);
extern unsigned* TESObjectREFR_GetHandle(Actor*,unsigned*);
extern Scene* TESTopicInfo_StartSceneOnEnd(TESTopicInfo*,unsigned*);
extern Scene* TESTopicInfo_RunResult(TESTopicInfo*,TOPIC_INFO_RESULT_SCRIPT,unsigned*,bool);
extern Scene* TESTopicInfo_GetScene(TESTopicInfo*);
extern void TESObjectREFR_SetSceneDialogueActionsComplete(Actor*);
extern Response* DialogueItem_GetCurrentResponse(DialogueItem*);

extern float AiFormulas_GetSpeechChallangeXP(unsigned,SpeakerRef*);
extern void DialogueMenuUtils_ShowSpeechChallengeAnim();
extern void SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded();
extern Actor* TESForm_GetFormByNumericID(unsigned);

inline void Actor::SetSoundCallback(char state)
{
    Actor* form = TESForm_GetFormByNumericID(formID);
    if (form) {
        Actor* actor = form->formType == 65 ? form : 0;
        if (actor) {
            actor->cSoundCallBackSet = state;
            actor->voiceFlags.set(28);
        }
    }
}

void Actor::UpdateVoiceTimer(bool abForce)
{
    if (!voiceFlags.test(8) && fVoiceTimer == -1.0f && cSoundCallBackSet != 3) {
        voiceFlags.set(8);
        return;
    }
    if ((!voiceFlags.test(7) && process->GetPickNewIdle()) ||
        (fVoiceTimer != -1.0f && fVoiceTimer != 0.0f &&
         (!BSSoundHandle_IsValid(&process->GetSoundHandle(Voice)) || process->GetSoundHandle(Voice).IsPlaying())) || abForce) {
        fVoiceTimer -= appTimer_fDelta;
        DialogueItem* greeting = process->GetGreetingInfo();
        if (greeting && !greeting->subtitleShown && fVoiceTimer <= fDialoguePaddedAudioSubtitlePercent_uValue_str * fVoiceLengthTotal) {
            TESTopicInfo* info = greeting->info;
            unsigned subtype = greeting->topic ? greeting->topic->subtype : 125;
            if (info && subtype - 113 > 3) {
                bool emphasis = info->subtitleType == 3;
                SubtitleManager* subtitles = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
                SubtitleManager_ShowSubtitle(subtitles,this,process->GetSubtitleItem(),info,emphasis);
            }
            greeting->subtitleShown = true;
        }
        if (this != TESObjectREFR_pPlayerRefr && greeting && greeting->info && ((unsigned char)~(greeting->info->flags >> 11) & 1) && process->GetTryTalkTimer() != -1.0f) {
            bool bflavoreplaying = false;
            graph.table->query(&graph,28,&bflavoreplaying);
            float elapsed = appTimer_fDelta;
            process->SetTryTalkTimer(process->GetTryTalkTimer() - elapsed);
            if (!process->IsPlayingPCap() && process->GetPickNewIdle() && !bflavoreplaying && process->GetTryTalkTimer() <= 0) {
                PlayTalkIdle(0,str_empty);
                process->SetTryTalkAmount(process->GetTryTalkAmount()+1);
            }
        }
        if (!((unsigned char)(dialogueFlags >> 6) & 1) && fVoiceTimer < fAIPercentSpokenRunStartSceneEnd_uValue_str) {
            DialogueItem* item = process->GetGreetingInfo();
            if (item) {
                if (!item->HasNextResponse()) {
                    item->RunStartSceneOnEndResult();
                    dialogueFlags |= 64;
                }
            } else if (TESTopicInfo* info = extra->GetExtraSayToTopicInfo()) {
                unsigned handle;
                TESTopicInfo_StartSceneOnEnd(info,TESObjectREFR_GetHandle(this,&handle));
                dialogueFlags |= 64;
            }
        }
        float threshold = fAIPercentSpokenRunEndResult_uValue_str;
        if (process->IsPlayingPCap()) threshold = fAIPercentPCapSpokenRunEndResult_uValue_str;
        Scene* scene = methods->getScene(this);
        if (!((unsigned char)(dialogueFlags >> 1) & 1) && fVoiceTimer < threshold) {
            DialogueItem* item = process->GetGreetingInfo();
            if (item) {
                if (!item->HasNextResponse()) {
                    item->RunResult(EndResult,false);
                    dialogueFlags |= 2;
                }
            } else if (TESTopicInfo* info = extra->GetExtraSayToTopicInfo()) {
                unsigned handle;
                TESTopicInfo_RunResult(info,EndResult,TESObjectREFR_GetHandle(this,&handle),false);
                dialogueFlags |= 2;
            }
            if ((unsigned char)(dialogueFlags >> 1) & 1) {
                item = process->GetGreetingInfo();
                if (item && scene && item->info && !item->HasNextResponse() && ((unsigned char)(item->info->flags >> 6) & 1) && TESTopicInfo_GetScene(item->info) != scene) {
                    scene->flags |= 0x100000;
                    item->finished = true;
                }
                TESObjectREFR_SetSceneDialogueActionsComplete(this);
            }
        }
        if (fVoiceTimer <= 0 || abForce) {
            SubtitleManager_HideSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager,this);
            dialogueFlags &= ~128u;
            TESTopicInfo* challenge = pPlayer_2->GetChallengeTestInfo();
            if (!(pPlayer_2->challengeFlags & 16) && this == TESObjectREFR_pPlayerRefr && challenge && challenge->GetSuccessLevel() == 1) {
                SmartPtr spspeaker = {0};
                unsigned handle = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->speaker;
                ResolveHandle(&handle,spspeaker);
                PlayerCharacter* player = pPlayer_2;
                unsigned level = challenge->GetChallengeLevel();
                SpeakerRef* speaker = spspeaker.ptr;
                player->RewardExperience(AiFormulas_GetSpeechChallangeXP(level,speaker),false,0,0);
                fVoiceTimer = fAISpeechChallengeRewardDelay_uValue_str;
                pPlayer_2->challengeFlags |= 16;
                DialogueMenuUtils_ShowSpeechChallengeAnim();
                SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded();
                if (speaker) speaker->handleRef.Drop();
            } else {
                DialogueItem* item = process->GetGreetingInfo();
                if (item && DialogueItem_GetCurrentResponse(item) && DialogueItem_GetCurrentResponse(item)->flags)
                    item->finished = true;
                process->SetSoundHandle(Voice,BSSoundHandle_NullHandle);
                fVoiceTimer = fVoiceLengthTotal = 0;
                if (((unsigned char)(dialogueFlags >> 3) & 1) && (this != TESObjectREFR_pPlayerRefr || pPlayer_2->dialogueHandle == BSUntypedPointerHandle_21_5_hNull)) {
                    SetSoundCallback(2);
                } else {
                    SetSoundCallback(1);
                }
                dialogueFlags &= ~2u;
                voiceFlags.set(7);
                dialogueFlags &= ~64u;
            }
        }
    }
    if (process)
        process->ModHelloTimer(-1.0f * appTimer_fDelta);
}
}   // namespace ns_Actor_UpdateVoiceTimer

// @f4 0x140dab4d0  game/ai/Actor.cpp:29569
namespace ns_Actor_CalculateViewDelta {
// src: reasoned name; three coordinates passed to the direction calculation.
struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct Actor;

// src: reasoned name; the object's table of virtual operations.
struct PositionedObjectVTable {
    float (*operations[230])(Actor*);
};

// src: reasoned name; only the position and virtual orientation are understood.
struct Actor {
    PositionedObjectVTable* vtable;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    NiPoint3 position;
};

extern float NiPoint3_GetZAngleFromVector(const NiPoint3* direction);
extern float GetAngleDelta_BGSProcedureActivate(float orientation, float direction);

// src: reasoned name; absolute horizontal heading difference to a position.
float Actor_CalculateViewDelta(Actor* object, const NiPoint3& arPoint)
{
    NiPoint3 vec;
    vec.x = arPoint.x - object->position.x;
    vec.y = arPoint.y - object->position.y;
    vec.z = arPoint.z - object->position.z;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    float heading = NiPoint3_GetZAngleFromVector(&vec);
    float orientation = object->vtable->operations[229](object);
    return fabsf(GetAngleDelta_BGSProcedureActivate(orientation, heading));
}
}   // namespace ns_Actor_CalculateViewDelta

// @f4 0x140dab560  game/ai/Actor.cpp:29581
namespace ns_Actor_CalculateViewDelta_float {
extern const NiPoint3 NiPoint3_ZERO;

class CombatUtilities {
public:
    static void GetAimAnglesFromVector(const NiPoint3 &arVector, float &arfHorizontalAngle, float &arfVerticalAngle) throw();
};
float GetAngleDelta(float afStartAngle, float afTargetAngle) throw();

enum ACTOR_LOS_LOCATION { kLOS_Eye = 1 };

class Actor {
public:
    virtual void Vfunc000() throw();
    virtual void Vfunc001() throw();
    virtual void Vfunc002() throw();
    virtual void Vfunc003() throw();
    virtual void Vfunc004() throw();
    virtual void Vfunc005() throw();
    virtual void Vfunc006() throw();
    virtual void Vfunc007() throw();
    virtual void Vfunc008() throw();
    virtual void Vfunc009() throw();
    virtual void Vfunc00A() throw();
    virtual void Vfunc00B() throw();
    virtual void Vfunc00C() throw();
    virtual void Vfunc00D() throw();
    virtual void Vfunc00E() throw();
    virtual void Vfunc00F() throw();
    virtual void Vfunc010() throw();
    virtual void Vfunc011() throw();
    virtual void Vfunc012() throw();
    virtual void Vfunc013() throw();
    virtual void Vfunc014() throw();
    virtual void Vfunc015() throw();
    virtual void Vfunc016() throw();
    virtual void Vfunc017() throw();
    virtual void Vfunc018() throw();
    virtual void Vfunc019() throw();
    virtual void Vfunc01A() throw();
    virtual void Vfunc01B() throw();
    virtual void Vfunc01C() throw();
    virtual void Vfunc01D() throw();
    virtual void Vfunc01E() throw();
    virtual void Vfunc01F() throw();
    virtual void Vfunc020() throw();
    virtual void Vfunc021() throw();
    virtual void Vfunc022() throw();
    virtual void Vfunc023() throw();
    virtual void Vfunc024() throw();
    virtual void Vfunc025() throw();
    virtual void Vfunc026() throw();
    virtual void Vfunc027() throw();
    virtual void Vfunc028() throw();
    virtual void Vfunc029() throw();
    virtual void Vfunc02A() throw();
    virtual void Vfunc02B() throw();
    virtual void Vfunc02C() throw();
    virtual void Vfunc02D() throw();
    virtual void Vfunc02E() throw();
    virtual void Vfunc02F() throw();
    virtual void Vfunc030() throw();
    virtual void Vfunc031() throw();
    virtual void Vfunc032() throw();
    virtual void Vfunc033() throw();
    virtual void Vfunc034() throw();
    virtual void Vfunc035() throw();
    virtual void Vfunc036() throw();
    virtual void Vfunc037() throw();
    virtual void Vfunc038() throw();
    virtual void Vfunc039() throw();
    virtual void Vfunc03A() throw();
    virtual void Vfunc03B() throw();
    virtual void Vfunc03C() throw();
    virtual void Vfunc03D() throw();
    virtual void Vfunc03E() throw();
    virtual void Vfunc03F() throw();
    virtual void Vfunc040() throw();
    virtual void Vfunc041() throw();
    virtual void Vfunc042() throw();
    virtual void Vfunc043() throw();
    virtual void Vfunc044() throw();
    virtual void Vfunc045() throw();
    virtual void Vfunc046() throw();
    virtual void Vfunc047() throw();
    virtual void Vfunc048() throw();
    virtual void Vfunc049() throw();
    virtual void Vfunc04A() throw();
    virtual void Vfunc04B() throw();
    virtual void Vfunc04C() throw();
    virtual void Vfunc04D() throw();
    virtual void Vfunc04E() throw();
    virtual void Vfunc04F() throw();
    virtual void Vfunc050() throw();
    virtual void Vfunc051() throw();
    virtual void Vfunc052() throw();
    virtual void Vfunc053() throw();
    virtual void Vfunc054() throw();
    virtual void Vfunc055() throw();
    virtual void Vfunc056() throw();
    virtual void Vfunc057() throw();
    virtual void Vfunc058() throw();
    virtual void Vfunc059() throw();
    virtual void Vfunc05A() throw();
    virtual void Vfunc05B() throw();
    virtual void Vfunc05C() throw();
    virtual void Vfunc05D() throw();
    virtual void Vfunc05E() throw();
    virtual void Vfunc05F() throw();
    virtual void Vfunc060() throw();
    virtual void Vfunc061() throw();
    virtual void Vfunc062() throw();
    virtual void Vfunc063() throw();
    virtual void Vfunc064() throw();
    virtual void Vfunc065() throw();
    virtual void Vfunc066() throw();
    virtual void Vfunc067() throw();
    virtual void Vfunc068() throw();
    virtual void Vfunc069() throw();
    virtual void Vfunc06A() throw();
    virtual void Vfunc06B() throw();
    virtual void Vfunc06C() throw();
    virtual void Vfunc06D() throw();
    virtual void Vfunc06E() throw();
    virtual void Vfunc06F() throw();
    virtual void Vfunc070() throw();
    virtual void Vfunc071() throw();
    virtual void Vfunc072() throw();
    virtual void Vfunc073() throw();
    virtual void Vfunc074() throw();
    virtual void Vfunc075() throw();
    virtual void Vfunc076() throw();
    virtual void Vfunc077() throw();
    virtual void Vfunc078() throw();
    virtual void Vfunc079() throw();
    virtual void Vfunc07A() throw();
    virtual void Vfunc07B() throw();
    virtual void Vfunc07C() throw();
    virtual void Vfunc07D() throw();
    virtual void Vfunc07E() throw();
    virtual void Vfunc07F() throw();
    virtual void Vfunc080() throw();
    virtual void Vfunc081() throw();
    virtual void Vfunc082() throw();
    virtual void Vfunc083() throw();
    virtual void Vfunc084() throw();
    virtual void Vfunc085() throw();
    virtual void Vfunc086() throw();
    virtual void Vfunc087() throw();
    virtual void Vfunc088() throw();
    virtual void Vfunc089() throw();
    virtual void Vfunc08A() throw();
    virtual void Vfunc08B() throw();
    virtual void Vfunc08C() throw();
    virtual void Vfunc08D() throw();
    virtual void Vfunc08E() throw();
    virtual void Vfunc08F() throw();
    virtual void Vfunc090() throw();
    virtual void Vfunc091() throw();
    virtual void Vfunc092() throw();
    virtual void Vfunc093() throw();
    virtual void Vfunc094() throw();
    virtual void Vfunc095() throw();
    virtual void Vfunc096() throw();
    virtual void Vfunc097() throw();
    virtual void Vfunc098() throw();
    virtual void Vfunc099() throw();
    virtual void Vfunc09A() throw();
    virtual void Vfunc09B() throw();
    virtual void Vfunc09C() throw();
    virtual void Vfunc09D() throw();
    virtual void Vfunc09E() throw();
    virtual void Vfunc09F() throw();
    virtual void Vfunc0A0() throw();
    virtual void Vfunc0A1() throw();
    virtual void Vfunc0A2() throw();
    virtual void Vfunc0A3() throw();
    virtual void Vfunc0A4() throw();
    virtual void Vfunc0A5() throw();
    virtual void Vfunc0A6() throw();
    virtual void Vfunc0A7() throw();
    virtual void Vfunc0A8() throw();
    virtual void Vfunc0A9() throw();
    virtual void Vfunc0AA() throw();
    virtual void Vfunc0AB() throw();
    virtual void Vfunc0AC() throw();
    virtual void Vfunc0AD() throw();
    virtual void Vfunc0AE() throw();
    virtual void Vfunc0AF() throw();
    virtual void Vfunc0B0() throw();
    virtual void Vfunc0B1() throw();
    virtual void Vfunc0B2() throw();
    virtual void Vfunc0B3() throw();
    virtual void Vfunc0B4() throw();
    virtual void Vfunc0B5() throw();
    virtual void Vfunc0B6() throw();
    virtual void Vfunc0B7() throw();
    virtual void Vfunc0B8() throw();
    virtual void Vfunc0B9() throw();
    virtual void Vfunc0BA() throw();
    virtual void Vfunc0BB() throw();
    virtual void Vfunc0BC() throw();
    virtual void Vfunc0BD() throw();
    virtual void Vfunc0BE() throw();
    virtual void Vfunc0BF() throw();
    virtual void Vfunc0C0() throw();
    virtual void Vfunc0C1() throw();
    virtual void Vfunc0C2() throw();
    virtual void Vfunc0C3() throw();
    virtual void Vfunc0C4() throw();
    virtual void Vfunc0C5() throw();
    virtual void Vfunc0C6() throw();
    virtual void Vfunc0C7() throw();
    virtual void Vfunc0C8() throw();
    virtual void Vfunc0C9() throw();
    virtual void Vfunc0CA() throw();
    virtual void Vfunc0CB() throw();
    virtual void Vfunc0CC() throw();
    virtual void Vfunc0CD() throw();
    virtual void Vfunc0CE() throw();
    virtual void Vfunc0CF() throw();
    virtual void Vfunc0D0() throw();
    virtual void Vfunc0D1() throw();
    virtual void Vfunc0D2() throw();
    virtual void Vfunc0D3() throw();
    virtual void Vfunc0D4() throw();
    virtual void Vfunc0D5() throw();
    virtual void Vfunc0D6() throw();
    virtual void Vfunc0D7() throw();
    virtual void Vfunc0D8() throw();
    virtual void Vfunc0D9() throw();
    virtual void Vfunc0DA() throw();
    virtual void Vfunc0DB() throw();
    virtual void Vfunc0DC() throw();
    virtual void Vfunc0DD() throw();
    virtual void Vfunc0DE() throw();
    virtual void Vfunc0DF() throw();
    virtual void Vfunc0E0() throw();
    virtual void Vfunc0E1() throw();
    virtual void Vfunc0E2() throw();
    virtual void Vfunc0E3() throw();
    virtual void Vfunc0E4() throw();
    virtual void Vfunc0E5() throw();
    virtual void GetEyeAngles(float &arfEyeHeading, float &arfEyeLooking) const throw();
    virtual void Vfunc0E7() throw();
    virtual void Vfunc0E8() throw();
    virtual void Vfunc0E9() throw();
    virtual void Vfunc0EA() throw();
    virtual void Vfunc0EB() throw();
    virtual void Vfunc0EC() throw();
    virtual void Vfunc0ED() throw();
    virtual void Vfunc0EE() throw();
    virtual void Vfunc0EF() throw();
    virtual void Vfunc0F0() throw();
    virtual void Vfunc0F1() throw();
    virtual void Vfunc0F2() throw();
    virtual void Vfunc0F3() throw();
    virtual void Vfunc0F4() throw();
    virtual void Vfunc0F5() throw();
    virtual void Vfunc0F6() throw();
    virtual void Vfunc0F7() throw();
    virtual void Vfunc0F8() throw();
    virtual void Vfunc0F9() throw();
    virtual void Vfunc0FA() throw();
    virtual void Vfunc0FB() throw();
    virtual void Vfunc0FC() throw();
    virtual void Vfunc0FD() throw();
    virtual void Vfunc0FE() throw();
    virtual void Vfunc0FF() throw();
    virtual void Vfunc100() throw();
    virtual void Vfunc101() throw();
    virtual void Vfunc102() throw();
    virtual void Vfunc103() throw();
    virtual void Vfunc104() throw();
    virtual void Vfunc105() throw();
    virtual void Vfunc106() throw();
    virtual void Vfunc107() throw();
    virtual void Vfunc108() throw();
    virtual void Vfunc109() throw();
    virtual void Vfunc10A() throw();
    virtual void Vfunc10B() throw();
    virtual void Vfunc10C() throw();
    virtual void Vfunc10D() throw();
    virtual void Vfunc10E() throw();
    virtual void Vfunc10F() throw();
    virtual void Vfunc110() throw();
    virtual void Vfunc111() throw();
    virtual void Vfunc112() throw();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const throw();

    void CalculateViewDelta(const NiPoint3 &arPoint, float afHeight, float &arfHeadingDelta, float &arfLookingDelta) const;
};

// src: PC_PDB_2019 0x140dab560
void Actor::CalculateViewDelta(const NiPoint3 &arPoint, float afHeight, float &arfHeadingDelta, float &arfLookingDelta) const {
    NiPoint3 eyeAngle = NiPoint3_ZERO;
    GetEyeAngles(eyeAngle.z, eyeAngle.x);
    NiPoint3 targetAngle = NiPoint3_ZERO;
    NiPoint3 targetVec = arPoint - CalculateLOSLocation(kLOS_Eye);
    CombatUtilities::GetAimAnglesFromVector(targetVec, targetAngle.z, targetAngle.x);
    arfHeadingDelta = GetAngleDelta(eyeAngle.z, targetAngle.z);
    arfLookingDelta = -GetAngleDelta(eyeAngle.x, targetAngle.x);
    if (arfLookingDelta < 0.0f && afHeight > 0.0f) {
        CombatUtilities::GetAimAnglesFromVector(NiPoint3(targetVec.x, targetVec.y, targetVec.z + afHeight), targetAngle.z, targetAngle.x);
        float fdelta = -GetAngleDelta(eyeAngle.x, targetAngle.x);
        arfLookingDelta = fdelta < 0.0f ? fdelta : 0.0f;
    }
}
}   // namespace ns_Actor_CalculateViewDelta_float

// @f4 0x140dab730  game/ai/Actor.cpp:29617
namespace ns_Actor_IsPointInCurrentAimCone {

float GetAngleDelta(float first, float second);

class IAnimationGraphManagerHolder {
public:
    enum Variable { kAimLimitLeft = 29, kAimLimitRight, kAimActive, kAimLimitsEnabled };

    bool GetGraphVariable(Variable key, float& value) const { return vtable->GetFloat(this, key, value); }
    bool GetGraphVariable(Variable key, bool& value) const { return vtable->GetBool(this, key, value); }

private:
    struct VTable {
        void (*precedingMethods[0x80 / sizeof(void*)])();
        bool (*GetFloat)(const IAnimationGraphManagerHolder*, Variable, float&);
        bool (*GetBool)(const IAnimationGraphManagerHolder*, Variable, bool&);
    };
    const VTable* vtable;
};

class Actor {
public:
    bool IsPointInCurrentAimCone(const NiPoint3& point) const;

private:
    float GetHeading() const { return vtable->GetHeading(this); }

    struct VTable {
        void (*precedingMethods[0x638 / sizeof(void*)])();
        float (*GetHeading)(const Actor*);
    };
    const VTable* vtable;
    char beforeGraphHolder[0x48 - sizeof(void*)];
    IAnimationGraphManagerHolder graphHolder;
    char beforeLocation[0xd0 - 0x50];
    NiPoint3 location;
};

// src: PC_PDB_2019 0x140dab730
bool Actor::IsPointInCurrentAimCone(const NiPoint3& point) const
{
    const NiPoint3 vec = point - location;
    float delta;
    if (vec.x == 0.0f && vec.y == 0.0f) {
        delta = 0.0f;
    } else {
        const float targetHeading = vec.GetZAngleFromVector();
        delta = GetAngleDelta(GetHeading(), targetHeading);
    }

    float faimHeadingMaxLeft = 0.0f, faimHeadingMaxRight = 0.0f;
    bool aimActive = false, limitsEnabled = true;
    graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimActive, aimActive);
    graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitsEnabled, limitsEnabled);

    float leftRadians, rightRadians;
    if (aimActive && limitsEnabled &&
        graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitLeft, faimHeadingMaxLeft) &&
        graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitRight, faimHeadingMaxRight)) {
        const float radiansPerDegree = 0.01745329238474369f;
        leftRadians = faimHeadingMaxLeft * radiansPerDegree;
        rightRadians = faimHeadingMaxRight * radiansPerDegree;
    } else {
        rightRadians = 0.0f;
        leftRadians = 0.0f;
    }
    if (!(delta >= 0.0f))
        return leftRadians >= -delta;
    return rightRadians >= delta;
}
}   // namespace ns_Actor_IsPointInCurrentAimCone

// @f4 0x140dab8b0  game/ai/Actor.cpp:29632
namespace ns_Actor_CalculateAimDelta {

float GetAngleDelta(float afAngle1, float afAngle2);

class Actor {
public:
    const NiPoint3& GetPosition() const { return kLocation; }
    float GetAimHeading() const;
    float CalculateAimDelta(const NiPoint3& arPoint) const;

    char pad_0[0xd0];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 0x140dab8b0
float Actor::CalculateAimDelta(const NiPoint3& arPoint) const
{
    NiPoint3 vec = arPoint - GetPosition();
    if (vec.x == 0.0f && vec.y == 0.0f) {
        return 0.0f;
    }
    float fAngle = vec.GetZAngleFromVector();
    float fHeading = GetAimHeading();
    return fabs(GetAngleDelta(fHeading, fAngle));
}
}   // namespace ns_Actor_CalculateAimDelta

// @f4 0x140dab940  game/ai/Actor.cpp:29643

// src: PC_PDB_2019 0x140dab940
bool Actor::CanAimAtPoint(const NiPoint3& arPoint, float afMaxRotation) const
{
    if (CalculateAimDelta(arPoint) < afMaxRotation * 2.0f * 0.5f)
    {
        if (!GetHeadingFixed() || IsPointInCurrentAimCone(arPoint))
            return true;
    }
    return false;
}

// @f4 0x140dab9f0  game/ai/Actor.cpp:29664
namespace ns_Actor_IsPointInHeadingCone_2 {

float NiPoint3_GetZAngleFromVector(NiPoint3* v);
float GetAngleDelta_BGSProcedureActivate(float a, float b);

class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float GetHeading();

    bool Actor_IsPointInHeadingCone_2(const NiPoint3& target, float minAngle, float maxAngle);

    char pad08[0xd0 - 8];
    float x;                           // 0xd0
    float y;                           // 0xd4
    float z;                           // 0xd8
};

bool Actor::Actor_IsPointInHeadingCone_2(const NiPoint3& arPoint, float afLeftFOV, float afRightFOV)
{
    NiPoint3 vec;
    vec.x = arPoint.x - x;
    vec.y = arPoint.y - y;
    vec.z = arPoint.z - z;
    float result = 0.0f;
    if (vec.x != 0.0f || vec.y != 0.0f)
    {
        float angle = NiPoint3_GetZAngleFromVector(&vec);
        result = GetAngleDelta_BGSProcedureActivate(GetHeading(), angle);
    }
    return result > -afLeftFOV && result < afRightFOV;
}
}   // namespace ns_Actor_IsPointInHeadingCone_2

// @f4 0x140dabac0  game/ai/Actor.cpp:29674
namespace ns_Actor_CalculateHeadingDelta {
struct NiPoint3
{
    float x, y, z;
};

float NiPoint3_GetZAngleFromVector(NiPoint3* v);
float GetAngleDelta_BGSProcedureActivate(float a, float b);

class Actor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual float V199();

    float Actor_CalculateHeadingDelta(const NiPoint3& target);

    char pad08[0xd0 - 8];
    float x;                           // 0xd0
    float y;                           // 0xd4
    float z;                           // 0xd8
};

float Actor::Actor_CalculateHeadingDelta(const NiPoint3& arPoint)
{
    NiPoint3 vec;
    vec.x = arPoint.x - x;
    vec.y = arPoint.y - y;
    vec.z = arPoint.z - z;
    float result = 0.0f;
    if (vec.x != 0.0f || vec.y != 0.0f)
    {
        float angle = NiPoint3_GetZAngleFromVector(&vec);
        result = GetAngleDelta_BGSProcedureActivate(V199(), angle);
        result = result < 0.0f ? -result : result;
    }
    return result;
}
}   // namespace ns_Actor_CalculateHeadingDelta

// @f4 0x140dafdc0  game/ai/Actor.cpp:21646
namespace ns_Actor_GetLookAtHeading {
// src: PC_PDB_2019 0x140dafdc0

extern uint8_t IMovementQueryState_TypeString[];


struct FaceTargetSourceData
{
    int32_t type;        // 0x00
    NiPoint3 position;   // 0x04
    float heading;       // 0x10
};

class IMovementQueryState
{
public:
    virtual void Unused0();
    virtual FaceTargetSourceData* GetSourceData();
};

class MovementControllerNPC
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual IMovementQueryState* GetFaceTargetSource(const void* type);
};

class ActorState
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void DoGetFaceTargetSource(NiPoint3& source, NiPoint3& orientation) const;
};

class Actor
{
public:
    uint8_t pad_0x000[0x128];
    ActorState state;                              // 0x128
    uint8_t pad_0x130[0x1e8];
    MovementControllerNPC* spMovementController;   // 0x318

    float GetAimHeading() const;
    float GetLookAtHeading() const;
};

float Actor::GetLookAtHeading() const
{
    MovementControllerNPC* controller = this->spMovementController;
    IMovementQueryState* source = nullptr;

    if (!controller || (source = controller->GetFaceTargetSource(IMovementQueryState_TypeString)) == nullptr)
        return FLT_MAX;

    FaceTargetSourceData* data = source->GetSourceData();
    if (data->type == 1)
        return data->heading;

    if ((uint32_t)(data->type - 2) <= 1)
    {
        NiPoint3 faceTargetSource;
        NiPoint3 faceTargetOrientation;

        this->state.DoGetFaceTargetSource(faceTargetSource, faceTargetOrientation);

        NiPoint3 lookAtVector(data->position.x - faceTargetSource.x,
                              data->position.y - faceTargetSource.y,
                              data->position.z - faceTargetSource.z);

        if (lookAtVector.x == 0.0f && lookAtVector.y == 0.0f)
            return this->GetAimHeading();

        return lookAtVector.GetZAngleFromVector();
    }

    return FLT_MAX;
}
}   // namespace ns_Actor_GetLookAtHeading

// @f4 0x140db04f0  game/ai/Actor.cpp:21401
namespace ns_Actor_FindClosestReachableLocation {
union Diff
{
    struct { float x, y, z, w; } f;
    __m128 m;
};

__forceinline float SqrLength(const Diff& d)
{
    __m128 sq = _mm_mul_ps(d.m, d.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}

class BSPathingLocation
{
public:
    NiPoint3 kPosition;
    char pad0c[0x24];
};

template <class T> class BSScrapArray
{
public:
    void* pAllocator;
    T* pData;          // +0x08
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize; // +0x18
    unsigned int pad1c;
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int i) const { return pData[i]; }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3 kLocation; // +0xd0
    unsigned int FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const;
};

unsigned int Actor::FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const
{
    float fClosest = 3.402823466e+38f;
    unsigned int uiClosest = (unsigned int)-1;
    for (unsigned int i = 0; i < arLocations.size(); ++i)
    {
        Diff diff;
        diff.f.x = arLocations[i].kPosition.x - kLocation.x;
        diff.f.y = arLocations[i].kPosition.y - kLocation.y;
        diff.f.z = arLocations[i].kPosition.z - kLocation.z;
        float fDistSq = SqrLength(diff);
        if (fDistSq < fClosest)
        {
            fClosest = fDistSq;
            uiClosest = i;
        }
    }
    return uiClosest;
}
}   // namespace ns_Actor_FindClosestReachableLocation

// @f4 0x140db0da0  game/ai/Actor.cpp:19493
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_CalculateCachedEyeLevel {
#define NIPOINT3_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

// src: PC_PDB_2019 (NiAVObject: its world translation at 0xa0)
class NiAVObject
{
public:
    char cData00[0xa0];
    NiPoint3 kWorldTranslate;   // 0xa0
};

// src: PC_PDB_2019 (MiddleHighProcessData: flags at 0x2c, the cached eye level at 0x14; names assumed)
class MiddleHighProcessData
{
public:
    char cData00[0x14];
    float fCachedEyeLevel;   // 0x14
    char cData18[0x14];
    unsigned int uiFlags;    // 0x2c
};

// src: PC_PDB_2019 (AIProcess: the middle-high data at 0x58)
class AIProcess
{
public:
    char cData00[0x58];
    MiddleHighProcessData* pMiddleHigh;   // 0x58

    MiddleHighProcessData* GetMiddleHigh() const { return pMiddleHigh; }
};

// src: PC_PDB_2019 (PlayerCharacter: the default eye height at 0xb90; name assumed)
class PlayerCharacter
{
public:
    char cData000[0xb90];
    float fDefaultEyeHeight;   // 0xb90
};

extern PlayerCharacter* pPlayer_2;   // the player

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual NiPoint3 GetLookingAtLocation() const;   // slot 123 (+0x3d8) (name assumed)
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)
    float GetScale() const;
};

// src: PC_PDB_2019 (Actor: its process at 0x300)
class Actor : public TESObjectREFR
{
public:
    float CalculateCachedEyeLevel() const;

    char cData008[0x300 - 0x08];
    AIProcess* pCurrentProcess;   // 0x300

    MiddleHighProcessData* GetMiddleHighProcess() const
    {
        return pCurrentProcess ? pCurrentProcess->GetMiddleHigh() : 0;
    }
};

// The actor's eye height above its feet: from its head when it has 3D, else the player's default scaled; it is cached
// in the actor's process.
// src: PC_PDB_2019 0x140db0da0
float Actor::CalculateCachedEyeLevel() const
{
    NiAVObject* p3D = Get3D(false);
    float fEyeLevel = (p3D ? GetLookingAtLocation() : NiPoint3(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z)).z;
    if (!p3D || fEyeLevel == 0.0f)
    {
        const float fDefaultHeight = pPlayer_2->fDefaultEyeHeight;
        fEyeLevel = fDefaultHeight * GetScale();
    }
    else
        fEyeLevel -= p3D->kWorldTranslate.z;
    MiddleHighProcessData* pMiddleHigh = GetMiddleHighProcess();
    if (pMiddleHigh)
    {
        pMiddleHigh->uiFlags |= 0x200;
        pMiddleHigh->fCachedEyeLevel = fEyeLevel;
    }
    return fEyeLevel;
}
}   // namespace ns_Actor_CalculateCachedEyeLevel
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140db4cf0  game/ai/Actor.cpp:17971
namespace ns_Actor_DoTriggerPain {
struct Actor;
struct Object3;
struct Object4;

struct Actor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int, unsigned char);
    uint8_t pad8[0x128];
    int m130; // +0x130
    uint8_t pad134[0x1cc];
    AIProcess* m300; // +0x300
    uint8_t pad308[0x16c];
    float m474; // +0x474
    void DoTriggerPain(bool apArg2, bool apArg3);
};


struct Object3
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x1e0];
    unsigned int m1e0; // +0x1e0
};

extern Object3* BSTSingletonSDMBase_pinstanceS_VATS;
extern Object4* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float fGetHitPainMult_uValue_str;
extern float fPainDelay_uValue_str;
extern float fRumblePainTime_uValue_str;
extern float fRumblePainStrength_uValue_str;
extern void* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
void* ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* TESImageSpaceModifier_GetGetHit();
void* AIProcess_SetVoiceTimer(void*, float, float);
float AIProcess_GetVoiceTimer(void*);
void* CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(void*, Actor*, int, int, int, unsigned char, float);
void* Rumble_AddDiscreteRumble(int, float, float);

void Actor::DoTriggerPain(bool abVoice, bool abBlur)
{
    unsigned char result = vf192(0, abBlur);
    if (result == 0)
    {
        if ((((unsigned int)m130 >> 0x15) & 0xf) == 0 || (((unsigned int)m130 >> 0x15) & 0xf) == 7)
        {
            if (((m130 & 0x1e0000) != 0x80000 && m300 != 0) && m300->ucProcessLevel == 0)
            {
                float result2 = AIProcess_GetVoiceTimer(m300);
                if (m474 < result2)
                {
                    if (m474 > (result2 - fPainDelay_uValue_str))
                    {
                        return;
                    }
                }
                AIProcess_SetVoiceTimer(m300, m474 + fPainDelay_uValue_str, fPainDelay_uValue_str);
                if (this == TESObjectREFR_pPlayerRefr)
                {
                    if (abBlur != 0 && BSTSingletonSDMBase_pinstanceS_VATS->m40 == 0)
                    {
                        void* result4 = TESImageSpaceModifier_GetGetHit();
                        ImageSpaceModifierInstanceForm_Trigger(result4, fGetHitPainMult_uValue_str, 0);
                    }
                    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m1e0 <= 0)
                    {
                        Rumble_AddDiscreteRumble(Rumble::SMALL_MOTOR, fRumblePainStrength_uValue_str, fRumblePainTime_uValue_str);
                    }
                }
                if (abVoice != 0)
                {
                    CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, this, 0, 3, 0x1c, 0, -1.0f);
                }
            }
        }
    }
}
}   // namespace ns_Actor_DoTriggerPain

// @f4 0x140db62f0  game/ai/Actor.cpp:15993
namespace ns_Actor_CanHeadTrack {
inline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}
class Actor;
class TESObjectREFR;
class AIProcess;
class RefrInteraction;
class bhkCharacterController;
class NiPoint3;
extern bhkCharacterController* AIProcess_GetCharController(AIProcess*) throw();
extern bool TESObjectREFR_HasInteraction(const TESObjectREFR*) throw();
extern bool TESObjectREFR_GetInteraction(const TESObjectREFR*, void*) throw();
extern bool RefrInteraction_IsInteractionTarget(const RefrInteraction*, const TESObjectREFR*) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const void*, void*) throw();
extern float Actor_GetMaxHeadTrackDistance(const Actor*) throw();
extern bool Actor_GetMoving(const Actor*) throw();
extern float NiPoint3_GetZAngleFromVector(const NiPoint3*) throw();
extern bool Actor_RequestLOS(Actor*, Actor*, int) throw();
extern bool Actor_Request360LOS(Actor*, Actor*, int) throw();
extern int Actor_RequestDetectionLevel(Actor*, Actor*, int) throw();
extern Actor *pPlayer_2, *TESObjectREFR_pPlayerRefr;
extern float fAIMaxLargeCreatureHeadTrackDistance_uValue_str, fAIMaxHeadTrackDistanceFromPC_uValue_str, fAIMaxHeadTrackDistanceWhileMoving_uValue_str, DEG_1_Actor, TWOPI_Actor;

class bhkCharacterController {
public:
    char motion[0x37c];
    float fallTime;
};
class TESRace {
public:
    char form[0x1ac];
    int size;
};
class RefrInteraction {
public:
    virtual ~RefrInteraction() throw();
    long refCount;
};
struct InteractionPtr {
    RefrInteraction* ptr;
    InteractionPtr() : ptr(0) {}
    ~InteractionPtr() throw() {
        RefrInteraction* interaction = ptr;
        if (interaction && !_InterlockedDecrement(&interaction->refCount))
            delete interaction;
    }
};
class NiPoint3 {
public:
    float x, y, z;
    explicit NiPoint3(__m128 v) : x(v.m128_f32[0]), y(v.m128_f32[1]), z(v.m128_f32[2]) {}
};
struct RefrVTable {
    void* formMethods[140];
    void* (*Get3D)(const TESObjectREFR*) throw();
};
class TESObjectREFR {
public:
    RefrVTable* methods;
    void* Get3D() const throw() { return methods->Get3D(this); }
    char formHeader[8];
    unsigned int formFlags;
    char formInfo[6];
    unsigned char formType;
    char formTail[5];
    BSHandleRefObject handleRef;
    char referenceData[0xc8-0x30];
    float angleZ;
    __m128 position;
};
struct NiPointer {
    TESObjectREFR* ptr;
    template<class H> explicit NiPointer(const H& handle) : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &ptr); }
    ~NiPointer() throw() { if (ptr) ptr->handleRef.DecRefCount(); }
};
template<int Index, int Age> class BSUntypedPointerHandle {
public:
    unsigned int bits;
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) : H(other) {}

};
class AIProcess {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentHeadTrackTarget() const throw();
    BSPointerHandle<TESObjectREFR> GetLastHeadTrackTarget() const throw();
};
struct ActorState;
struct ActorStateVTable { void* methods[36]; int (*GetState)(ActorState*); };
struct ActorState { ActorStateVTable* methods; };
class Actor : public TESObjectREFR {
public:
    char referenceComponents[0x128-0xe0];
    ActorState state;
    char actorData[0x300-0x130];
    AIProcess* pCurrentProcess;
    char processData[0x418-0x308];
    TESRace* pRace;
    char raceData[0x440-0x420];
    unsigned int uiMoreFlags;
    bool CanHeadTrack(const TESObjectREFR& arRef, bool abCheckLineOfSight) throw();
};

// src: PC_PDB_2019 0x140db62f0
bool Actor::CanHeadTrack(const TESObjectREFR& arRef, bool abCheckLineOfSight) throw()
{
    bhkCharacterController* controller = pCurrentProcess ? AIProcess_GetCharController(pCurrentProcess) : 0;
    Actor* target = arRef.formType == 65 ? static_cast<Actor*>(const_cast<TESObjectREFR*>(&arRef)) : 0;
    if (this != TESObjectREFR_pPlayerRefr && controller &&
        (controller->fallTime < 0.0f || controller->fallTime > (pRace->size == 3 ? fAIMaxLargeCreatureHeadTrackDistance_uValue_str : fAIMaxHeadTrackDistanceFromPC_uValue_str)))
        return false;
    {
        InteractionPtr spinteraction;
        if (this == &arRef || HasBit(arRef.formFlags, 11) || !arRef.Get3D() ||
            (TESObjectREFR_HasInteraction(this) && TESObjectREFR_GetInteraction(this, &spinteraction) && RefrInteraction_IsInteractionTarget(spinteraction.ptr, &arRef)))
            return false;
    }
    NiPoint3 delta(_mm_sub_ps(arRef.position, position));
    float distance = TESObjectREFR_GetDistanceSqFromReference(&arRef, this, false, true, true);
    bool tracking = false;
    if (HasBit(uiMoreFlags, 3) || &arRef == NiPointer(pCurrentProcess->GetCurrentHeadTrackTarget()).ptr)
        tracking = true;
    float maxDistance = Actor_GetMaxHeadTrackDistance(this);
    float angle;
    if (Actor_GetMoving(this)) {
        angle = DEG_1_Actor * 90.0f;
        maxDistance = fAIMaxHeadTrackDistanceWhileMoving_uValue_str;
    } else {
        angle = tracking ? DEG_1_Actor * 180.0f : DEG_1_Actor * 120.0f;
    }
    if (distance > maxDistance * maxDistance) return false;
    if (distance < 10000.0f && &arRef != pPlayer_2 && &arRef != NiPointer(pCurrentProcess->GetLastHeadTrackTarget()).ptr)
        return false;
    if (delta.x == 0 && delta.y == 0)
        return false;
    float heading = NiPoint3_GetZAngleFromVector(&delta) - angleZ;
    if (heading > 3.14159274f) heading -= TWOPI_Actor;
    if (heading < -3.14159274f) heading += TWOPI_Actor;
    if (fabsf(heading) > angle) return false;
    if (target) {
        if (this != TESObjectREFR_pPlayerRefr && target != TESObjectREFR_pPlayerRefr &&
            state.methods->GetState(&state) && target->state.methods->GetState(&target->state))
            return false;
        if (abCheckLineOfSight) {
            bool los = Actor_RequestLOS(this, target, DETECTION_PRIORITY_NORMAL);
            bool los360 = Actor_Request360LOS(this, target, DETECTION_PRIORITY_NORMAL);
            int level = Actor_RequestDetectionLevel(this, target, DETECTION_PRIORITY_NORMAL);
            if ((this != TESObjectREFR_pPlayerRefr && level <= 0) || (target == pPlayer_2 && tracking && !los360) ||
                (Actor_GetMoving(this) && !los))
                return false;
        }
    }
    return true;
}
}   // namespace ns_Actor_CanHeadTrack

// @f4 0x140db6ec0  game/ai/Actor.cpp:34571
namespace ns_Actor_GetAimHeading {

class CombatUtilities {
public:
    static NiPoint3& CalculateHeadingVector(float heading, float pitch, const NiPoint3& rotation,
                                            NiPoint3& headingVector);
};

// Unmodeled virtual methods before the slots used here.
template <unsigned Index>
class AnimationSlot;

template <unsigned Count>
class AnimationSlots : public AnimationSlots<Count - 1> {
    virtual void Unmodeled(AnimationSlot<Count>*);
};

template <>
class AnimationSlots<0> {
    virtual void Unmodeled(AnimationSlot<0>*);
};

class IAnimationGraphManagerHolder : public AnimationSlots<15> {
public:
    virtual bool GetGraphVariable(unsigned id, float& value) const;
};

class TESObjectREFR : public AnimationSlots<141> {
public:
    virtual bool IsThirdPerson() const;

private:
    unsigned char unmodeledReferenceState[0x40];
};

class Actor : public TESObjectREFR, public IAnimationGraphManagerHolder {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
    float GetLooking() const;
    float GetAimHeading() const;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;

enum AimGraphVariable {
    kAimHeading = 0x16,
    kAimPitch = 0x17
};

// src: PC_PDB_2019 0x140db6ec0
float Actor::GetAimHeading() const {
    float fresult = 0.0f;
    NiPoint3 actorRotation;
    GetActorRotation(actorRotation);
    if (actorRotation.x == 0.0f && actorRotation.y == 0.0f) {
        GetGraphVariable(kAimHeading, fresult);
        return actorRotation.z - fresult;
    }

    float faimHeading = 0.0f;
    float faimLooking = 0.0f;
    if (this == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsThirdPerson()) {
        faimHeading = 0.0f;
        faimLooking = GetLooking();
    } else if (GetGraphVariable(kAimHeading, faimHeading) && GetGraphVariable(kAimPitch, faimLooking)) {
        faimHeading = -faimHeading;
        faimLooking = -faimLooking;
    } else {
        return actorRotation.z;
    }

    NiPoint3 aimVector;
    CombatUtilities::CalculateHeadingVector(faimHeading, faimLooking, actorRotation, aimVector);
    return aimVector.GetZAngleFromVector();
}
}   // namespace ns_Actor_GetAimHeading

// @f4 0x140db7010  game/ai/Actor.cpp:34601
#pragma push_macro("VF")
namespace ns_Actor_GetAimLooking {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x48 - 8];
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
#define VF(n) virtual void Unk##n();
  VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15)
#undef VF
  virtual bool GetGraphVariableImpl(unsigned int auiGraphVarID, float &arOut) const;
};

class TESObjectREFR;
struct ReferenceVTable {
  void *methods0[0x470 / 8];
  bool (*Is3rdPersonVisible)(const TESObjectREFR *);
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
  char refData[0x110 - 0x50];
};

class Actor : public TESObjectREFR {
public:
  float GetLooking() const;
  NiPoint3 &GetActorRotation(NiPoint3 &arRotation) const;
  float GetAimLooking() const;
};


extern Actor *TESObjectREFR_pPlayerRefr;
extern ReferenceVTable **pPlayer_2;

extern const float NI_HALF_PI_Actor;

static inline float NiASin(float fValue) {
  if (fValue > -1.0f) {
    if (fValue < 1.0f)
      return asinf(fValue);
    return NI_HALF_PI_Actor;
  }
  return -NI_HALF_PI_Actor;
}

// src: PC_PDB_2019 0x140db7010
float Actor::GetAimLooking() const {
  float fresult = 0.0f;
  if (this == TESObjectREFR_pPlayerRefr && !(*pPlayer_2)->Is3rdPersonVisible((const TESObjectREFR *)pPlayer_2))
    return GetLooking();
  NiPoint3 actorRotation;
  GetActorRotation(actorRotation);
  if (actorRotation.x == 0.0f && actorRotation.y == 0.0f) {
    GetGraphVariableImpl(0x17, fresult);
    return actorRotation.x - fresult;
  }
  float faimHeading = 0.0f;
  float faimLooking = 0.0f;
  if (this == TESObjectREFR_pPlayerRefr && !(*pPlayer_2)->Is3rdPersonVisible((const TESObjectREFR *)pPlayer_2)) {
    faimHeading = 0.0f;
    faimLooking = GetLooking();
  } else {
    if (!GetGraphVariableImpl(0x16, faimHeading) || !GetGraphVariableImpl(0x17, faimLooking))
      return actorRotation.x;
    faimHeading = -faimHeading;
    faimLooking = -faimLooking;
  }
  NiPoint3 aimVector;
  CombatUtilities::CalculateHeadingVector(faimHeading, faimLooking, actorRotation, aimVector);
  return -NiASin(aimVector.z);
}
}   // namespace ns_Actor_GetAimLooking
#pragma pop_macro("VF")

// @f4 0x140db7380  game/ai/Actor.cpp:34639
namespace ns_Actor_GetDesiredAimHeading {
// src: PC_PDB_2019 0x140db7380


// What the movement interface's slot 1 returns: a kind code and a world point.
struct MovementTarget {
    int iKind;       // 0x00
    NiPoint3 Point;  // 0x04
};

// The interface found below (type not identified).
class IMovementQueryState {
public:
    virtual ~IMovementQueryState();
    virtual const MovementTarget* VirtualSlot01() const;
};

// Interface ID object (runtime-initialized, bss).
extern void* IMovementQueryState_TypeString;

// MovementControllerAI slot 3 looks up an interface by the ID object passed in (compares its first qword
// against the controller's interface table under a read lock).
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual IMovementQueryState* VirtualSlot03(void* const* apInterfaceID);
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class Actor {
public:
    virtual ~Actor();

    float GetAimHeading() const;
    float GetDesiredAimHeading() const;

    void* pUnknown008[25];                                // 0x008 .. 0x0CF
    NiPoint3 Location;                                    // 0x0D0 (TESObjectREFR data)
    void* pUnknown0E0[71];                                // 0x0E0 .. 0x317
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // 0x318
};

float Actor::GetDesiredAimHeading() const {
    float fHeading = FLT_MAX;
    if (spMovementController) {
        IMovementQueryState* pInterface = spMovementController->VirtualSlot03(&IMovementQueryState_TypeString);
        if (pInterface) {
            const MovementTarget* pTarget = pInterface->VirtualSlot01();
            if (pTarget->iKind == 2 || pTarget->iKind == 3) {
                NiPoint3 vec = pTarget->Point - Location;
                if (vec.x == 0.0f && vec.y == 0.0f) {
                    fHeading = GetAimHeading();
                } else {
                    fHeading = vec.GetZAngleFromVector();
                }
            }
        }
    }
    if (fHeading < FLT_MAX) {
        return fHeading;
    }
    return GetAimHeading();
}
}   // namespace ns_Actor_GetDesiredAimHeading

// @f4 0x140db7440  game/ai/Actor.cpp:34655
namespace ns_Actor_GetDesiredAimLooking {

extern "C" BSFixedString IMovementQueryState_TypeString;
extern "C" const float NI_HALF_PI_Actor;

struct MovementTarget
{
    unsigned int eType;
    NiPoint3 kPos;
};

// Interface and slot names below are reasoned guesses.
class IMovementQueryState
{
public:
    virtual void UnknownVirtual0();
    virtual MovementTarget* GetTarget();
};

class MovementControllerNPC
{
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual IMovementQueryState* GetInterface(const BSFixedString& kName);
};

class Actor
{
public:
    uint64_t uiUnknown00;           // meaning unknown
    uint64_t uiUnknown08;           // meaning unknown
    uint64_t uiUnknown10;           // meaning unknown
    uint64_t uiUnknown18;           // meaning unknown
    uint64_t uiUnknown20;           // meaning unknown
    uint64_t uiUnknown28;           // meaning unknown
    uint64_t uiUnknown30;           // meaning unknown
    uint64_t uiUnknown38;           // meaning unknown
    uint64_t uiUnknown40;           // meaning unknown
    uint64_t uiUnknown48;           // meaning unknown
    uint64_t uiUnknown50;           // meaning unknown
    uint64_t uiUnknown58;           // meaning unknown
    uint64_t uiUnknown60;           // meaning unknown
    uint64_t uiUnknown68;           // meaning unknown
    uint64_t uiUnknown70;           // meaning unknown
    uint64_t uiUnknown78;           // meaning unknown
    uint64_t uiUnknown80;           // meaning unknown
    uint64_t uiUnknown88;           // meaning unknown
    uint64_t uiUnknown90;           // meaning unknown
    uint64_t uiUnknown98;           // meaning unknown
    uint64_t uiUnknownA0;           // meaning unknown
    uint64_t uiUnknownA8;           // meaning unknown
    uint64_t uiUnknownB0;           // meaning unknown
    void* pParentCell;
    NiPoint3 kAngle;
    float fUnknownCC;                 // meaning unknown
    NiPoint3 kLocation;
    float fUnknownDC;                 // meaning unknown
    uint64_t uiUnknownE0;           // meaning unknown
    uint64_t uiUnknownE8;           // meaning unknown
    uint64_t uiUnknownF0;           // meaning unknown
    uint64_t uiUnknownF8;           // meaning unknown
    uint64_t uiUnknown100;           // meaning unknown
    uint64_t uiUnknown108;           // meaning unknown
    uint64_t uiUnknown110;           // meaning unknown
    uint64_t uiUnknown118;           // meaning unknown
    uint64_t uiUnknown120;           // meaning unknown
    uint64_t uiUnknown128;           // meaning unknown
    uint64_t uiUnknown130;           // meaning unknown
    uint64_t uiUnknown138;           // meaning unknown
    uint64_t uiUnknown140;           // meaning unknown
    uint64_t uiUnknown148;           // meaning unknown
    uint64_t uiUnknown150;           // meaning unknown
    uint64_t uiUnknown158;           // meaning unknown
    uint64_t uiUnknown160;           // meaning unknown
    uint64_t uiUnknown168;           // meaning unknown
    uint64_t uiUnknown170;           // meaning unknown
    uint64_t uiUnknown178;           // meaning unknown
    uint64_t uiUnknown180;           // meaning unknown
    uint64_t uiUnknown188;           // meaning unknown
    uint64_t uiUnknown190;           // meaning unknown
    uint64_t uiUnknown198;           // meaning unknown
    uint64_t uiUnknown1A0;           // meaning unknown
    uint64_t uiUnknown1A8;           // meaning unknown
    uint64_t uiUnknown1B0;           // meaning unknown
    uint64_t uiUnknown1B8;           // meaning unknown
    uint64_t uiUnknown1C0;           // meaning unknown
    uint64_t uiUnknown1C8;           // meaning unknown
    uint64_t uiUnknown1D0;           // meaning unknown
    uint64_t uiUnknown1D8;           // meaning unknown
    uint64_t uiUnknown1E0;           // meaning unknown
    uint64_t uiUnknown1E8;           // meaning unknown
    uint64_t uiUnknown1F0;           // meaning unknown
    uint64_t uiUnknown1F8;           // meaning unknown
    uint64_t uiUnknown200;           // meaning unknown
    uint64_t uiUnknown208;           // meaning unknown
    uint64_t uiUnknown210;           // meaning unknown
    uint64_t uiUnknown218;           // meaning unknown
    uint64_t uiUnknown220;           // meaning unknown
    uint64_t uiUnknown228;           // meaning unknown
    uint64_t uiUnknown230;           // meaning unknown
    uint64_t uiUnknown238;           // meaning unknown
    uint64_t uiUnknown240;           // meaning unknown
    uint64_t uiUnknown248;           // meaning unknown
    uint64_t uiUnknown250;           // meaning unknown
    uint64_t uiUnknown258;           // meaning unknown
    uint64_t uiUnknown260;           // meaning unknown
    uint64_t uiUnknown268;           // meaning unknown
    uint64_t uiUnknown270;           // meaning unknown
    uint64_t uiUnknown278;           // meaning unknown
    uint64_t uiUnknown280;           // meaning unknown
    uint64_t uiUnknown288;           // meaning unknown
    uint64_t uiUnknown290;           // meaning unknown
    uint64_t uiUnknown298;           // meaning unknown
    uint64_t uiUnknown2A0;           // meaning unknown
    uint64_t uiUnknown2A8;           // meaning unknown
    uint64_t uiUnknown2B0;           // meaning unknown
    uint64_t uiUnknown2B8;           // meaning unknown
    uint64_t uiUnknown2C0;           // meaning unknown
    uint64_t uiUnknown2C8;           // meaning unknown
    uint64_t uiUnknown2D0;           // meaning unknown
    uint64_t uiUnknown2D8;           // meaning unknown
    uint64_t uiUnknown2E0;           // meaning unknown
    uint64_t uiUnknown2E8;           // meaning unknown
    uint64_t uiUnknown2F0;           // meaning unknown
    uint64_t uiUnknown2F8;           // meaning unknown
    uint64_t uiUnknown300;           // meaning unknown
    uint64_t uiUnknown308;           // meaning unknown
    uint64_t uiUnknown310;           // meaning unknown
    MovementControllerNPC* spMovementController;

    float GetAimLooking() const;
    float GetDesiredAimLooking() const;
};

// Gamebryo NiMath inline; the target inlines it.
inline float NiASin(float fValue)
{
    if (fValue > -1.0f) {
        if (fValue < 1.0f)
            return float(asin(fValue));
        return NI_HALF_PI_Actor;
    }
    return -NI_HALF_PI_Actor;
}

// src: PC_PDB_2019 0x140db7440
float Actor::GetDesiredAimLooking() const
{
    if (spMovementController) {
        IMovementQueryState* pSource = spMovementController->GetInterface(IMovementQueryState_TypeString);
        if (pSource) {
            MovementTarget* pTarget = pSource->GetTarget();
            if (pTarget->eType - 2 <= 1) {
                float fX = pTarget->kPos.x - kLocation.x;
                float fY = pTarget->kPos.y - kLocation.y;
                float fZ = pTarget->kPos.z - kLocation.z;
                float fLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
                float fPitch = -NiASin(fZ / fLength);
                if (fPitch < FLT_MAX)
                    return fPitch;
            }
        }
    }
    return GetAimLooking();
}
}   // namespace ns_Actor_GetDesiredAimLooking

// @f4 0x140dbb570  game/ai/Actor.cpp:7610
namespace ns_Actor_InitializeAnimationGraphVariables {
class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>
    GraphPtr;
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();

protected:
  virtual bool InitializeAnimationGraphVariables(const GraphPtr &) const;
};
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
class Event;
}
class TESNPC;
struct OBJ_REFR {
  char orientationAndLocation[0x20];
  TESNPC *pObjectReference;
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  char referenceState[0xc0 - 0x50];
  OBJ_REFR data;
  char loadedState[0x110 - 0xe8];
  float GetScale() const;
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetEulerAngles(NiPoint3 &) const;
  virtual float DoGetMovementSpeed() const;
  virtual float DoGetAnimationSpeed() const;
  virtual float DoGetCurrentSpeed() const;
  virtual void DoGetRotationSpeed(NiPoint3 &) const;
};
class ActorState : public IMovementState {
public:
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4,
      nMeleeAttackState : 3, bTalkingToPlayer : 1, bForceRun : 1,
      bForceSneak : 1, bHeadTracking : 1;
  unsigned bReanimating : 1, nWeaponState : 3, bWantBlocking : 1,
      bFlightBlocked : 1, nRecoil : 2, bAllowFlying : 1, bStaggered : 1,
      bInWrongProcessLevel : 1, nStance : 3, nGunState : 4;
};
extern float AIProcess_GetDesiredSpeed(const AIProcess *);
enum SEX { kMale, kFemale };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
  char processState[0x300 - 0x138];

public:
  AIProcess *pCurrentProcess;
  SEX GetAnimationSex() const;
  bool IsOnMount() const;
  const TESNPC *GetActorBase() const { return data.pObjectReference; }
  unsigned GetKnockState() const { return nKnockState; }
  unsigned GetGunState() const { return nGunState; }
  unsigned GetStance() const { return nStance; }
  void GetRotationSpeed(NiPoint3 &speed) const { DoGetRotationSpeed(speed); }
  void GetWeight(NiPoint3 &result) const;

  float GetAnimationSpeed() const {
    return pCurrentProcess && !IsOnMount() ? AIProcess_GetDesiredSpeed(pCurrentProcess)
                                           : 0.0f;
  }
  float GetPitch() const {
    return pCurrentProcess ? pCurrentProcess->GetPitch() : 0.0f;
  }

protected:
  virtual bool
  InitializeAnimationGraphVariables(const GraphPtr &aspAnimGraph) const;
};
class TESNPC {
public:
  const NiPoint3 &GetWeight(const TESObjectREFR &, NiPoint3 &) const;
};
inline void Actor::GetWeight(NiPoint3 &result) const {
  GetActorBase()->GetWeight(*this, result);
}
extern bool BShkbAnimationGraph_SetVariableImpl_float(BShkbAnimationGraph *, const BSFixedString &, float);
extern bool BShkbAnimationGraph_SetVariableImpl_bool(BShkbAnimationGraph *, const BSFixedString &, bool);
extern bool BShkbAnimationGraph_SetVariableImpl_int(BShkbAnimationGraph *, const BSFixedString &, int);
class BGSChargenUtils {
public:
  static bool ConvertWeightToTriangleCoord(NiPoint2 &, const NiPoint3 &);
  static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2 &);
};
extern bool BGSEntryPoint_HandleEntryPoint(int, const Actor *, ...);
extern BSFixedString FixedStrings_strAnimVariableScaleName, FixedStrings_strIsPlayer, FixedStrings_strIsNPC, FixedStrings_striIsPlayer,
    FixedStrings_strIsFirstPerson, FixedStrings_strHumanoidFootIKEnable, FixedStrings_ActorMobilityNotFullyCrippled, FixedStrings_strIsFemale, FixedStrings_strSyncLocomotionState,
    FixedStrings_strBodyMorphOffset, FixedStrings_strSyncTurnState, FixedStrings_strSyncForwardState, FixedStrings_strSyncStrafeState, FixedStrings_strSyncSightedState,
    FixedStrings_strWeaponDrawnSyncState, FixedStrings_strIsInSneak, FixedStrings_strAnimationDriven, FixedStrings_strAllowRotation, FixedStrings_strSyncJumpState,
    FixedStrings_strFemaleOffset;
extern bool bHumanoidFootIKEnableS_uValue_str;
extern const float RAD_TO_DEG_Actor, DEG_TO_RAD_Actor;
extern float fSmallAngleSpeedS_Actor;

// src: PC_PDB_2019 0x140dbb570
bool Actor::InitializeAnimationGraphVariables(
    const GraphPtr &aspAnimGraph) const {
  if (aspAnimGraph.ptr) {
    BShkbAnimationGraph_SetVariableImpl_float(aspAnimGraph.ptr, FixedStrings_strAnimVariableScaleName, GetScale());
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strIsPlayer, false);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strIsNPC, true);
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_striIsPlayer, 0);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strIsFirstPerson, false);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strHumanoidFootIKEnable, bHumanoidFootIKEnableS_uValue_str);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_ActorMobilityNotFullyCrippled, GetKnockState() != 7);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strIsFemale,
                  GetAnimationSex() == kFemale);
    float speed = GetAnimationSpeed();
    int moving = speed >= 5.0f;
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncLocomotionState, moving);
    NiPoint2 triWeight;
    NiPoint3 morphWeights;
    GetWeight(morphWeights);
    BGSChargenUtils::ConvertWeightToTriangleCoord(triWeight, morphWeights);
    BShkbAnimationGraph_SetVariableImpl_float(
        aspAnimGraph.ptr, FixedStrings_strBodyMorphOffset,
        BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(triWeight));
    int direction = 1;
    NiPoint3 currentRotationSpeed;
    GetRotationSpeed(currentRotationSpeed);
    float turn = -(currentRotationSpeed.z * RAD_TO_DEG_Actor);
    if (fabsf(turn) * DEG_TO_RAD_Actor >= fSmallAngleSpeedS_Actor)
      direction = turn > 0 ? 2 : 0;
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncTurnState, direction);
    int steep = 0, downward = 0;
    if (moving) {
      float pitch = GetPitch();
      const float pi = 3.14159265358979323846f;
      if (pitch > pi)
        pitch = fmodf(pitch - -pi, 2 * pi) - pi;
      else if (pitch < -pi)
        pitch = fmodf(pitch - -pi, 2 * pi) + pi;
      downward = pitch <= 0;
      steep = fabsf(pitch) > pi / 2;
    }
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncForwardState, steep);
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncStrafeState, downward);
    unsigned posture = GetGunState();
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncSightedState, ((posture - 6) & ~2u) == 0);
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strWeaponDrawnSyncState, 1);
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strIsInSneak, GetStance() == 1);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strAnimationDriven, false);
    BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.ptr, FixedStrings_strAllowRotation, false);
    BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.ptr, FixedStrings_strSyncJumpState, 0);
    BShkbAnimationGraph_SetVariableImpl_float(aspAnimGraph.ptr, FixedStrings_strFemaleOffset,
                  GetAnimationSex() == kFemale ? 1.0f : 0.0f);
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::SET_BOOLEAN_GRAPH_VARIABLE, this, aspAnimGraph.ptr);
    return true;
  }
  return false;
}
}   // namespace ns_Actor_InitializeAnimationGraphVariables

// @f4 0x140dbcfc0  game/ai/Actor.cpp:6490
namespace ns_Actor_ModifyMovementData {
// src: PC_PDB_2019 0x140dbcfc0

extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern bool bAllowGraphDrivenS_uValue_str;
extern float real_3c23d70a;
extern float real_3f800000;
}

namespace {
struct ActionState { uint8_t unk00[0x434]; uint32_t unk434; uint8_t unk438[0x5]; uint8_t unk43d; };
struct SubObject { void** vtable; };
struct Entity
{
    void** vtable;
    uint8_t unk08[0x50];
    SubObject unk58;
    uint8_t unk60[0x2a0];
    void* unk300;
};
struct GlobalData { uint8_t unk00[0x30]; void* unk30; };
typedef bool (__fastcall *CheckFn)(Entity* obj);
typedef __m128 (__fastcall *ScaleFn)(SubObject* self, void* arg);
extern "C" {
ActionState* AIProcess_GetCharController(void* context);
bool Actor_IsGraphSetGraphDriven(Entity* obj);
bool Actor_IsAnimationDriven(Entity* obj);
GlobalData* BSTSingletonImplicit_ActorValue_QInstance();
}
struct VecOut { float x; float y; float z; };
} // namespace

void Actor_ModifyMovementData(Entity* obj, void* unused, VecOut* arMoveDelta)
{
    if (obj->unk300)
    {
        ActionState* state = AIProcess_GetCharController(obj->unk300);
        if (state && state->unk43d && state->unk434 > 0)
        {
            arMoveDelta->x = NiPoint3_ZERO;
            arMoveDelta->y = NiPoint3_ZERO_y;
            arMoveDelta->z = NiPoint3_ZERO_z;
            return;
        }
    }
    if (Actor_IsGraphSetGraphDriven(obj))
    {
        bool first = ((CheckFn)obj->vtable[0x115])(obj);
        if (!first)
        {
            bool second = ((CheckFn)obj->vtable[0x123])(obj);
            if (!second && bAllowGraphDrivenS_uValue_str != second)
                return;
        }
    }
    if (Actor_IsAnimationDriven(obj))
        return;
    GlobalData* global = BSTSingletonImplicit_ActorValue_QInstance();
    void** vtable = obj->unk58.vtable;
    SubObject* sub = &obj->unk58;
    __m128 raw = ((ScaleFn)vtable[1])(sub, global->unk30);
    float scale = fabsf(_mm_cvtss_f32(raw)) * real_3c23d70a;
    if (scale == 0.0f)
        scale = real_3f800000;
    (&arMoveDelta->x)[0] = (&arMoveDelta->x)[0] * scale;
    (&arMoveDelta->y)[0] = (&arMoveDelta->y)[0] * scale;
    (&arMoveDelta->z)[0] = (&arMoveDelta->z)[0] * scale;
}
}   // namespace ns_Actor_ModifyMovementData

// @f4 0x140dbe170  game/ai/Actor.cpp:33873
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_ProcessEvent_bhkCharacterMoveFinishEvent {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value = 0) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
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
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class NiAVObject;
class TESObjectCELL : public TESForm { public: bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; } };
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL* pParentCell;
  char rotation[16];
  NiPoint3 Location;
  char referenceState[0x110 - 0xdc];
  struct Methods {
    void* formMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
  };
  NiAVObject* Get3D() { return (*reinterpret_cast<Methods**>(this))->Get3D(this); }
};
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent { public: const NiPoint3 PosNiC; };
class hknpCharacterContext {};
class bhkCharacterController {
public:
  char controllerState[0x160];
  hkVector4f OutVelocity;
  char movementState[0x2a0 - 0x170];
  hknpCharacterContext Context;
  char contextState[0x300 - 0x2a1];
  unsigned iFlags;
  bool Flag(unsigned bit) const { return (iFlags >> bit) & 1; }
  char airState[0x442 - 0x304];
  bool bInAirPreMove;
  float GetFallDistance() const;
};
class AIProcess { public: bhkCharacterController* GetCharController(); };
class TESRace {
public:
  char raceData[0x1a0];
  unsigned uiFlags;
  bool Flag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent> {
public:
  char processState[0x300 - 0x158];
  AIProcess* pCurrentProcess;
  char actorData[0x418 - 0x308];
  TESRace* pRace;
  bhkCharacterController* GetCharController() const { return pCurrentProcess ? pCurrentProcess->GetCharController() : 0; }
  bool DoDamage(float, Actor*);
protected:
  virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent&, BSTEventSource<bhkCharacterMoveFinishEvent>*);
};
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_Actor[4];
extern float fHk2BSScaleSC_Actor, fHardLandingDamageThreshold_uValue_str, fFallLegDamageMult_uValue_str;
extern unsigned iFallLegDamageChance_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
  bool Play();
};
class BSAudioManager {
public:
  float GetListenerDistance(const NiPoint3&) const;
};
class BSAudio : public BSAudioManager {};
class ActorValueInfo;
class ActorValue {
public:
  char values[0x128];
  ActorValueInfo* pLEFT_MOBILITY_CONDITION;
  char mobilityValues[0x208-0x130];
  ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern int hknpCharacterContext_getState(hknpCharacterContext const *self);
namespace Workshop { bool IsNewWorkshopItem(TESObjectREFR&); }
namespace FootIKUtils { void SetPositionUsingCastResults(Actor&, const NiPoint3&); }
extern float CalcFallingDamage(class Actor & arActor, float afFallDistance, float afMinFallHeightMult);
namespace TESObjectREFR_Events { void SendOnPlayerFallLongDistance(float); }
extern class BSAudio & BSAudioManager_QInstance();
extern void BSAudioManager_GetSoundHandleByName(BSAudioManager *self, class BSSoundHandle & arHandle, char const * apSoundName, float afDistance, unsigned int auiUsageFlags, void * apData);
namespace BSRandom { int Int(int, int); }
extern class ActorValue & BSTSingletonImplicit_ActorValue_QInstance();
extern void Actor_ModActorValue_Actor_ActorValueOwner_2(Actor *self, int aeModifier, class ActorValueInfo const & arInfo, float afDelta, class Actor * apSource);
extern void TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface *self, class Actor * apActor, bool abVoice, bool abBlur);

inline float VerticalVelocity(const bhkCharacterController& controller) {
  __m128 height = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_16_Actor), controller.OutVelocity.m_quad);
  height = _mm_or_ps(_mm_shuffle_ps(height, height, 0x4e), height);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(height, height, 0xb1), height)) * fHk2BSScaleSC_Actor;
}
// src: PC_PDB_2019 0x140dbe170
BSEventNotifyControl Actor::ProcessEvent(const bhkCharacterMoveFinishEvent& arEventC,
                                         BSTEventSource<bhkCharacterMoveFinishEvent>*) {
  if (Get3D() && pParentCell) {
    bhkCharacterController* controller = GetCharController();
    if (controller && controller->bInAirPreMove &&
        (hknpCharacterContext_getState(&controller->Context) == 2 || hknpCharacterContext_getState(&controller->Context) == 1) &&
        VerticalVelocity(*controller) < 0) {
      BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
      TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0, ActionInput::Data());
      actionData.DoIt();
    }
    if (!Workshop::IsNewWorkshopItem(*this)) FootIKUtils::SetPositionUsingCastResults(*this, arEventC.PosNiC);
    if (controller && controller->Flag(7)) {
      if (!pRace->Flag(7) && !(pParentCell && pParentCell->Flag(4))) {
        float damage = CalcFallingDamage(*this, controller->GetFallDistance(), 1.0f);
        if (damage > 0.0f) {
          DoDamage(damage, 0);
          if (this == TESObjectREFR_pPlayerRefr) {
            TESObjectREFR_Events::SendOnPlayerFallLongDistance(damage);
            float distance = BSAudioManager_QInstance().GetListenerDistance(Location);
            BSSoundHandle fallHandle;
            if (!(fHardLandingDamageThreshold_uValue_str >= damage))
              BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), fallHandle, "FSTLandHardHeavy", distance, 0x12, 0);
            else
              BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), fallHandle, "FSTLandHardLight", distance, 0x12, 0);
            fallHandle.Play();
          }
          float limbDamage = fFallLegDamageMult_uValue_str * damage;
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < iFallLegDamageChance_uValue_str) {
            ActorValueInfo& leg = *BSTSingletonImplicit_ActorValue_QInstance().pLEFT_MOBILITY_CONDITION;
            Actor_ModActorValue_Actor_ActorValueOwner_2(this, AVM_DAMAGE, leg, -limbDamage, this);
          }
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < iFallLegDamageChance_uValue_str) {
            ActorValueInfo& leg = *BSTSingletonImplicit_ActorValue_QInstance().pRIGHT_MOBILITY_CONDITION;
            Actor_ModActorValue_Actor_ActorValueOwner_2(this, AVM_DAMAGE, leg, -limbDamage, this);
          }
          TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface_pInstance, this, true, true);
        }
      }
      controller->iFlags &= ~0x80;
    }
  }
  return kContinue;
}
}   // namespace ns_Actor_ProcessEvent_bhkCharacterMoveFinishEvent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140dc25b0  game/ai/Actor.cpp:5485
namespace ns_Actor_AdjustSpeedToSyncToFurnitureEntry {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *old = pObject;
    if (old &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
      delete old;
  }
  explicit BSTSmartPointer(T *ptr) : pObject(ptr) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
class IMovementPathManager : public IMovementInterface {
public:
  struct Methods {
    void *preceding[9];
    bool (*GetDistanceToGoal)(const IMovementPathManager *, float &);
  };
  bool GetDistanceToGoal(float &distance) const {
    return (*reinterpret_cast<Methods *const *>(this))
        ->GetDistanceToGoal(this, distance);
  }
};
extern const BSFixedString IMovementQueryPathFollowing_TypeString;
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual bool RegisterInterface(const BSFixedString &, IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
};
class MovementControllerAI : public IMovementControllerRegisterInterface,
                             public BSIntrusiveRefCounted {};
class MovementControllerNPC : public MovementControllerAI {};
class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  virtual float GetSpeed() const;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestState[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
class ActorMover {
public:
  bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
};
class IMovementState {
public:
  struct Methods {
    void *preceding[5];
    float (*DoGetMovementSpeed)(const IMovementState *);
  };
  Methods *methods;
  float GetMovementSpeed() const { return methods->DoGetMovementSpeed(this); }
  float DenormalizeSpeed(float) const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0x48 - 0x20];
  IAnimationGraphManagerHolder animationGraph;
};
template <unsigned IndexBits, unsigned AgeBits> struct BSUntypedPointerHandle {
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
struct BSPointerHandle : Handle {
  BSPointerHandle(const BSPointerHandle &other) { iBits = other.iBits; }
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
class AIProcess {
public:
  float GetFurnitureEntryFootstepDeltaTarget() const;
  BSPointerHandle<TESObjectREFR> GetCurrentFurniture() const;
  bool GetFurnitureEntryLeftFootFirst() const;
};
struct SyncPointArena;
extern void BSTObjectArena_dtor_BSFixedString_float(SyncPointArena *);
struct SyncPointArena : BSTObjectArenaScrapAllocBase {
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  SyncPointArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  ~SyncPointArena() { BSTObjectArena_dtor_BSFixedString_float(this); }
};
enum SyncPointTypes { LeftFoot, RightFoot };
namespace AnimationSystemUtils {
struct ActiveSyncInfo {
  SyncPointArena SyncPointA;
  float fCurrentTime, fTimeMultiplier, fDuration;
  ActiveSyncInfo() : fCurrentTime(0), fTimeMultiplier(1), fDuration(-1) {}
};
bool GetActiveSyncInfo(const IAnimationGraphManagerHolder &, ActiveSyncInfo &);
bool CalculateSpeedAdjustToSyncAnimationCycles(float, float,
                                               const ActiveSyncInfo &, float,
                                               const SyncPointTypes &, float &);
} // namespace AnimationSystemUtils
extern float fMaxSpeedPercentageDifferenceToAttemptFootSyncS_uValue_str;
class Actor : public TESObjectREFR {
public:
  char otherBases[0x128 - 0x50];
  IMovementState movementState;
  char actorState[0x300 - 0x130];
  AIProcess *pCurrentProcess;
  char AIState[0x10];
  BSTSmartPointer<MovementControllerNPC> spMovementController;
  ActorMover *GetCurrentActorMover() const;

protected:
  void AdjustSpeedToSyncToFurnitureEntry(float &) throw();
};
// src: PC_PDB_2019 0x140dc25b0
void Actor::AdjustSpeedToSyncToFurnitureEntry(float &arfSpeedToAdjust) throw() {
  BSTSmartPointer<MovementControllerNPC> controller(
      spMovementController.pObject);
  float footstepTime =
      pCurrentProcess ? pCurrentProcess->GetFurnitureEntryFootstepDeltaTarget()
                      : -1.0f;
  BSTSmartPointer<BSPathingRequest> sprequest;
  IMovementPathManager *path =
      controller ? static_cast<IMovementPathManager *>(
                       controller->GetInterface(IMovementQueryPathFollowing_TypeString))
                 : 0;
  if (pCurrentProcess && path &&
      pCurrentProcess->GetCurrentFurniture().iBits != BSUntypedPointerHandle_21_5_hNull &&
      footstepTime >= 0 &&
      GetCurrentActorMover()->GetCurrentRequest(sprequest) &&
      sprequest->spDefaultParameters) {
    float requested = movementState.DenormalizeSpeed(
        sprequest->spDefaultParameters->GetSpeed());
    float current = movementState.GetMovementSpeed();
    float fdistanceToGoal = 0;
    AnimationSystemUtils::ActiveSyncInfo syncInfo;
    if (fabsf(requested - current) < fMaxSpeedPercentageDifferenceToAttemptFootSyncS_uValue_str * requested &&
        path->GetDistanceToGoal(fdistanceToGoal) &&
        AnimationSystemUtils::GetActiveSyncInfo(animationGraph, syncInfo)) {
      float fadjustAmount = 0;
      AnimationSystemUtils::CalculateSpeedAdjustToSyncAnimationCycles(
          requested, fdistanceToGoal, syncInfo, footstepTime,
          pCurrentProcess->GetFurnitureEntryLeftFootFirst() ? LeftFoot
                                                            : RightFoot,
          fadjustAmount);
      arfSpeedToAdjust += fadjustAmount;
    }
  }
}
}   // namespace ns_Actor_AdjustSpeedToSyncToFurnitureEntry

// @f4 0x140dc2c40  game/ai/Actor.cpp:7364
namespace ns_Actor_UpdateSprinting {
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Immediate = 0, Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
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
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h)
      : uiHandle(h.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual void ValueSlot2();
  virtual void ValueSlot3();
  virtual void ValueSlot4();
  virtual void ValueSlot5();
  virtual void ModActorValue(int, const ActorValueInfo &, float);
};
class IAnimationGraphManagerHolder {
public:
  virtual void GraphSlot0();
  virtual void GraphSlot1();
  virtual void GraphSlot2();
  virtual void GraphSlot3();
  virtual void GraphSlot4();
  virtual void GraphSlot5();
  virtual void GraphSlot6();
  virtual void GraphSlot7();
  virtual void GraphSlot8();
  virtual void GraphSlot9();
  virtual void GraphSlot10();
  virtual void GraphSlot11();
  virtual void GraphSlot12();
  virtual void GraphSlot13();
  virtual void GraphSlot14();
  virtual void GraphSlot15();
  virtual void GraphSlot16();
  bool GraphBool(unsigned id) const {
    bool value = false;
    GetGraphVariableImpl(id, value);
    return value;
  }
  virtual bool GetGraphVariableImpl(unsigned, bool &) const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0x48 - 0x20];
  IAnimationGraphManagerHolder animation;
  void *keywordBase;
  ActorValueOwner values;
  char refData[0x110 - 0x60];
  BSPointerHandle<TESObjectREFR> GetHandle();
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  virtual void MagicSlot1();
  virtual void MagicSlot2();
  virtual void MagicSlot3();
  virtual bool IsInvulnerable() const;
  char magicState[16];
};
class IMovementState {
public:
  virtual void MovementSlot0();
  virtual void MovementSlot1();
  virtual void MovementSlot2();
  virtual void MovementSlot3();
  virtual void MovementSlot4();
  virtual float GetSpeed() const;
  virtual void MovementSlot6();
  virtual void MovementSlot7();
  virtual void MovementSlot8();
  virtual void MovementSlot9();
  virtual void MovementSlot10();
  virtual void MovementSlot11();
  virtual void MovementSlot12();
  virtual void MovementSlot13();
  virtual void MovementSlot14();
  virtual void MovementSlot15();
  virtual void MovementSlot16();
  virtual void MovementSlot17();
  virtual void MovementSlot18();
  virtual void MovementSlot19();
  virtual void MovementSlot20();
  virtual void MovementSlot21();
  virtual void MovementSlot22();
  virtual void MovementSlot23();
  virtual void MovementSlot24();
  virtual void MovementSlot25();
  virtual void MovementSlot26();
  virtual void MovementSlot27();
  virtual void MovementSlot28();
  virtual void MovementSlot29();
  virtual void MovementSlot30();
  virtual bool DoGetSprinting() const;
  float NormalizeSpeed(float) const;
};
class ActorState : public IMovementState {
  unsigned moveMode, flags;

protected:
  bool DoSetMoveModeBits(unsigned short);
  bool DoClearMoveModeBits(unsigned short);
};
class ActorValue {
public:
  ActorValueInfo *pHEALTH, *pACTION_POINTS;
  char attributes[0xc0 - 0x10];
  ActorValueInfo *pENDURANCE;
  char skills[0x190 - 0xc8];
  ActorValueInfo *pPOWER_ARMOR_BATTERY;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class Actor;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern float appTimer_fDelta, fSprintBatteryDrainRate_uValue_str, fOutOfBreathActionPointsRegenDelay_uValue_str;
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...);
namespace GamePlayFormulas {
float CalcSprintingActionPoints(float, float, float);
}
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &, float);
};
enum DIALOGUE_SUBTYPE { BreathLoop = 105, BreathOut = 110 };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  char movementData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char equipData[0x3ac - 0x308];
  float fEquippedWeight;
  char actorStateData[0x43c - 0x3b0];
  unsigned uiFlags;
  bool IsOverEncumbered() const;
  bool IsOnMount() const;
  BSPointerHandle<Actor> GetMountHandle() const;
  const ActorValueInfo &GetActionCostActorValue() const;
  void HeavyBreath(DIALOGUE_SUBTYPE, bool);
  void ForceUpdateCachedMovementType() throw(); // Q14: Nonthrowing while
                                                // actionData is live.
protected:
  float CalcEquippedWeight();
  void UpdateSprinting();
};
static inline bool TestBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
// src: PC_PDB_2019 0x140dc2c40
void Actor::UpdateSprinting() {
  bool allowRun = false;
  if (IsOverEncumbered() && NormalizeSpeed(GetSpeed()) > 1.0f) {
    float foverEncumberedRunAllowed = 0;
    const ActorValueInfo &points = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
    if (values.GetActorValue(points) != 0)
      BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::SET_RUN_WHILE_OVER_ENCUMBERED, this, &foverEncumberedRunAllowed);
    allowRun = foverEncumberedRunAllowed != 0;
  }
  if (allowRun ||
      (DoGetSprinting() && !IsOnMount() && !IsInvulnerable() &&
       (this == TESObjectREFR_pPlayerRefr ||
        (TestBit(uiFlags, 1) &&
         GetHandle().uiHandle == pPlayer_2->GetMountHandle().uiHandle)))) {
    const ActorValueInfo &cost = GetActionCostActorValue();
    float before = values.GetActorValue(cost);
    float fdamage = 1;
    if (&cost == BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS) {
      const ActorValueInfo &endurance = *BSTSingletonImplicit_ActorValue_QInstance().pENDURANCE;
      float elapsed = appTimer_fDelta;
      float weight = IsOnMount() ? 0.0f
                                 : (fEquippedWeight < 0 ? CalcEquippedWeight()
                                                        : fEquippedWeight);
      fdamage = GamePlayFormulas::CalcSprintingActionPoints(
          weight, elapsed, values.GetActorValue(endurance));
    } else if (&cost == BSTSingletonImplicit_ActorValue_QInstance().pPOWER_ARMOR_BATTERY)
      fdamage = fSprintBatteryDrainRate_uValue_str * appTimer_fDelta;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_SPRINT_AP_DRAIN_RATE, this, &fdamage);
    values.ModActorValue(2, cost, -fdamage);
    if (values.GetActorValue(cost) <= 0) {
      if (before > 0) {
        if (&cost == BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS)
          HeavyBreath(BreathOut, true);
        if (pCurrentProcess)
          pCurrentProcess->SetRegenDelay(cost, fOutOfBreathActionPointsRegenDelay_uValue_str);
        BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        TESActionData actionData(ActionInput::Normal, this,
                                 defaults.objects[55], 0, ActionInput::Data(0));
        actionData.DoIt();
        ForceUpdateCachedMovementType();
      }
    } else if (&cost == BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS)
      HeavyBreath(BreathLoop, false);
  }
  bool sprinting = animation.GraphBool(11);
  if (sprinting != DoGetSprinting()) {
    if (sprinting)
      DoSetMoveModeBits(0x100);
    else
      DoClearMoveModeBits(0x100);
  }
}
}   // namespace ns_Actor_UpdateSprinting

// @f4 0x140dc30e0  game/ai/Actor.cpp:6958
extern float real_7f7fffff;

uint32_t Actor_DoGetEulerAngles(uint64_t self, uint64_t arRetAngles)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self - 0x68);
    const float value31 = real_7f7fffff;
    *reinterpret_cast<uint32_t*>(arRetAngles) = value1;
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(self - 0x64);
    const float value161 = *reinterpret_cast<const float*>(arRetAngles);
    *reinterpret_cast<uint32_t*>(arRetAngles + 0x4) = value131;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(self - 0x60);
    *reinterpret_cast<uint32_t*>(arRetAngles + 0x8) = value221;
    if (!(value31 != value161)) {
        *reinterpret_cast<uint32_t*>(arRetAngles) = 0;
    }
    return value221;
}

// @f4 0x140dc31d0  game/ai/Actor.cpp:6985
namespace ns_Actor_DoGetCurrentSpeed {

extern NiPoint3 NiPoint3_ZERO;

class MovementController {
public:
    virtual void Unk00();
};

class bhkCharacterController {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual void* GetPhysics();

    uint8_t unk008[0x248];
    NiPoint3 velocity;
};

class Actor {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual bool IsMovementBlocked(bool checkMount);

    uint8_t unk008[0x2f8];
    void* vehicle;
};

struct ActorHost;
Actor* Actor_GetControllingActor_Actor_Interaction(ActorHost* host);
bhkCharacterController* AIProcess_GetCharController(void* vehicle);
void TESObjectREFR_GetLinearVelocity(Actor* actor, NiPoint3* velocity);

struct SpeedSource {
    float Actor_DoGetCurrentSpeed();
};

// The current speed of the owning actor (its vehicle's speed when riding).
float SpeedSource::Actor_DoGetCurrentSpeed() {
    NiPoint3 linearVelocity(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    Actor* actor = Actor_GetControllingActor_Actor_Interaction(reinterpret_cast<ActorHost*>(reinterpret_cast<char*>(this) - 0x128));
    bhkCharacterController* body;
    if (actor->vehicle && (body = AIProcess_GetCharController(actor->vehicle)) != 0 && body->GetPhysics() && !actor->IsMovementBlocked(true)) {
        linearVelocity = body->velocity;
    } else {
        TESObjectREFR_GetLinearVelocity(actor, &linearVelocity);
    }
    return sqrtf(linearVelocity.x * linearVelocity.x + linearVelocity.y * linearVelocity.y + linearVelocity.z * linearVelocity.z);
}
}   // namespace ns_Actor_DoGetCurrentSpeed

// @f4 0x140dc3cd0  game/ai/Actor.cpp:7137
namespace ns_Actor_ModifyMovementTypeBasedOnCurrentState {
namespace Movement
{
    // src: PDB 1.10.155
    struct MaxSpeeds
    {
        float Speeds[7][4];
    };

    // src: PDB 1.10.155
    struct TypeData
    {
        BSFixedString TypeName;
        MaxSpeeds DefaultData;
        float fFloatHeight;
        float fFlightAngleGain;
    };
}

enum RaceFlag2
{
    RaceFlag2_AllowRun = 10
};

template <class E, class U>
struct BSTEnumSet
{
    U bits;

    bool IsSet(E flag) const
    {
        return (bits >> flag) & 1;
    }
};

// src: PDB 1.10.155
class TESRace
{
public:
    unsigned char pad_0000[0x180];
    struct RaceData
    {
        unsigned char pad_0000[0x58];
        BSTEnumSet<RaceFlag2, unsigned int> uiFlags2;
    } Data;
};

class Actor : public TESObjectREFR
{
public:
    unsigned char pad_0110[0x308];
    TESRace* pRace;

    void Actor_ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& arInOutMovementTypeData) const;
};

extern "C"
{
    extern const float real_3f800000;
    extern const float real_3c23d70a;
    extern const float real_42c80000;
    extern unsigned uiNumLegsToConsiderFullyCrippledSC;
    extern float fRotSpeedCondScaleMinSC_uValue_str;
    extern Actor* TESObjectREFR_pPlayerRefr;
}

extern "C"
{
    ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
    float TESObjectREFR_GetScale(Actor const* actor);
    void BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor* actor, float* value);
    float GamePlayFormulas_GetHavokMovementMult(float drawnWeaponWeight);
    float ActorUtils_GetDrawnWeaponWeight(Actor const* actor);
    bool Actor_CanRun(Actor const* actor);
    void Actor_ModifyMovementTypeBasedOnAnimationState(Actor const* actor, Movement::TypeData& movementTypeData);
    void Movement_MaxSpeeds_ModifyRotationSpeeds(Movement::MaxSpeeds* speeds, float factor);
    void Movement_MaxSpeeds_ModifyRunTranslationSpeeds(Movement::MaxSpeeds* speeds, float factor);
    void Movement_MaxSpeeds_ModifyTranslationSpeeds(Movement::MaxSpeeds* speeds, float factor);
    unsigned char Actor_GetMobilityCrippled(Actor const* actor);
}

// src: PC_PDB_2019 0x140dc3cd0
void Actor::Actor_ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& arInOutMovementTypeData) const
{
    Actor_ModifyMovementTypeBasedOnAnimationState(this, arInOutMovementTypeData);

    float fweightFactor = real_42c80000;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_DRAWN_WEAPON_WEIGHT_SPEED_EFFECT, const_cast<Actor*>(this), &fweightFactor);
    fweightFactor = fweightFactor * real_3c23d70a;

    const float drawnWeaponWeight = ActorUtils_GetDrawnWeaponWeight(this);
    const float havokMovementMultiplier = GamePlayFormulas_GetHavokMovementMult(drawnWeaponWeight);
    float v6 = real_3f800000;
    const float runSpeedFactor = (v6 - havokMovementMultiplier) * (v6 - fweightFactor) + havokMovementMultiplier;
    Movement_MaxSpeeds_ModifyRunTranslationSpeeds(&arInOutMovementTypeData.DefaultData, runSpeedFactor);

    const float scale = TESObjectREFR_GetScale(this);
    Movement_MaxSpeeds_ModifyTranslationSpeeds(&arInOutMovementTypeData.DefaultData, scale);

    ActorValue* actorValues = BSTSingletonImplicit_ActorValue_QInstance();
    const float speedValue = GetActorValue(*actorValues->pSPEED_MULT);
    const float speedValueFactor = fabsf(speedValue) * real_3c23d70a;
    if (speedValueFactor != 0.0f)
        v6 = speedValueFactor;
    Movement_MaxSpeeds_ModifyTranslationSpeeds(&arInOutMovementTypeData.DefaultData, v6);

    if (this == TESObjectREFR_pPlayerRefr || Actor_GetMobilityCrippled(this) != uiNumLegsToConsiderFullyCrippledSC || pRace->Data.uiFlags2.IsSet(RaceFlag2_AllowRun))
    {
        if (!Actor_CanRun(this))
        {
            unsigned int* speed = reinterpret_cast<unsigned int*>(&arInOutMovementTypeData.DefaultData.Speeds[0][2]);
            for (__int64 index = 7; index != 0; --index)
            {
                speed[0] = speed[-1];
                speed += 4;
            }
        }
    }
    else
    {
        Movement_MaxSpeeds_ModifyTranslationSpeeds(&arInOutMovementTypeData.DefaultData, 0.0f);
    }

    actorValues = BSTSingletonImplicit_ActorValue_QInstance();
    float rotationSpeedFactor = fRotSpeedCondScaleMinSC_uValue_str;
    const float rotationSpeedValue = GetActorValue(*actorValues->pROTATION_SPEED_CONDITION) * real_3c23d70a;
    if (rotationSpeedFactor <= rotationSpeedValue)
        rotationSpeedFactor = rotationSpeedValue;
    Movement_MaxSpeeds_ModifyRotationSpeeds(&arInOutMovementTypeData.DefaultData, rotationSpeedFactor);
    arInOutMovementTypeData.fFlightAngleGain = rotationSpeedFactor * arInOutMovementTypeData.fFlightAngleGain;
}
}   // namespace ns_Actor_ModifyMovementTypeBasedOnCurrentState

// @f4 0x140dc4520  game/ai/Actor.cpp:8468
namespace ns_Actor_ModifyAnimationUpdateData {
class IPostAnimationChannelUpdateFunctor;
struct BSAnimationUpdateData {
  float fDeltaTime;
  const NiPoint3 *pOptionalEyePosition;
  void *pUpdateFunctor;
  unsigned short usMinUpdateBones;
  bool bForceUpdate, bCanInterpolate, bVisible, bEnableFootIK;
};
class NiCamera {
public:
  char object[0xa0];
  NiPoint3 worldTranslate;
};
class BSLightingShaderProperty {
public:
  char shaderData[0x60];
  unsigned lastRenderPass;
};
class bhkNPCollisionObject {
public:
  bool IsBodyStatic() const;
  bool IsBodyStaticOrKeyframed() const;
};
class bhkCharacterController {
public:
  bhkNPCollisionObject *GetSupportBody() const;
};
class AIProcess {
public:
  float QMaxAlpha() const;
  BSLightingShaderProperty *GetLightingShaderProperty();
  bhkCharacterController *GetCharController();
};
class PlayerCamera {
public:
  bool QCameraEquals(unsigned) const;
};
class ActorValueInfo;
class ActorValue {
public:
  char actorValues[0x30];
  ActorValueInfo *pANIMATION_MULT;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &);
};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
};
class Actor;
struct ProcessLists {
  char processes[0x90];
  Actor *detectedActor;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_VATS;
extern unsigned S38_Actor;
extern float fMaxFrameCounterDifferenceToConsiderVisibleS_uValue_str, fmaxFrameDifferenceINIS_Actor, BSShaderManager_St_fTimerValues_4;
extern bool bUseAnimationBoneLOD_uValue_str;
extern unsigned short iMinBonesToGenerateWhileSittingS_uValue_str, iMinBonesForForceMinimalBoneUpdateS_uValue_str;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern NiCamera *Main_WorldRootCamera();
class Actor {
public:
  struct Methods {
    void *beforeGet3D[140];
    NiAVObject *(*Get3D)(Actor *);
    void *betweenQueries[150];
    bool (*CanInterpolate)(Actor *);
  } *methods;
  char referenceData[0x50];
  ActorValueOwner actorValues;
  char movementData[0x130 - 0x60];
  unsigned state, actionState;
  char eventSinks[0x168 - 0x138];
  void *postAnimationFunctor;
  char actorData[0x300 - 0x170];
  AIProcess *pCurrentProcess;
  char processData[0x418 - 0x308];
  TESRace *pRace;
  char animationData[0x43c - 0x420];
  unsigned uiFlags;
  bool ShouldBeRagdolled() const;

protected:
  void ModifyAnimationUpdateData(BSAnimationUpdateData &);
};
template <class T> inline bool HasBit(T flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
// src: PC_PDB_2019 0x140dc4520
void Actor::ModifyAnimationUpdateData(BSAnimationUpdateData &arUpdateData) {
  if (!(S38_Actor & 1)) {
    S38_Actor |= 1;
    fmaxFrameDifferenceINIS_Actor = fMaxFrameCounterDifferenceToConsiderVisibleS_uValue_str;
  }
  NiAVObject *root = methods->Get3D(this);
  arUpdateData.bVisible =
      root && (!pCurrentProcess || pCurrentProcess->QMaxAlpha() != 0.0f) &&
      (HasBit(pRace->flags, 7) || !HasBit(root->m_uFlags, 39) ||
       BSTSingletonSDMBase_pinstanceS_VATS->detectedActor == this);
  if (!arUpdateData.bVisible) {
    BSLightingShaderProperty *property =
        pCurrentProcess ? pCurrentProcess->GetLightingShaderProperty() : 0;
    arUpdateData.bVisible =
        property ? BSShaderManager_St_fTimerValues_4 - property->lastRenderPass < fmaxFrameDifferenceINIS_Actor
                 : false;
  }
  arUpdateData.pOptionalEyePosition =
      Main_WorldRootCamera() ? &Main_WorldRootCamera()->worldTranslate : 0;
  arUpdateData.pUpdateFunctor = &postAnimationFunctor;
  arUpdateData.bForceUpdate =
      arUpdateData.bForceUpdate || HasBit(uiFlags, 17) || HasBit(uiFlags, 29);
  arUpdateData.usMinUpdateBones = 0;
  if (!bUseAnimationBoneLOD_uValue_str || BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12) ||
      ShouldBeRagdolled() || (state & 0x1e00000) == 0xc00000)
    arUpdateData.usMinUpdateBones = 0xffff;
  else if (actionState & 0xc0000)
    arUpdateData.usMinUpdateBones = iMinBonesToGenerateWhileSittingS_uValue_str;
  else if (HasBit(uiFlags, 23))
    arUpdateData.usMinUpdateBones = iMinBonesForForceMinimalBoneUpdateS_uValue_str;
  uiFlags &= ~(1u << 17);
  arUpdateData.bCanInterpolate = methods->CanInterpolate(this);
  bool onMovingBody = false;
  if (pCurrentProcess) {
    bhkCharacterController *controller = pCurrentProcess->GetCharController();
    if (controller) {
      bhkNPCollisionObject *support = controller->GetSupportBody();
      if (support)
        onMovingBody =
            !support->IsBodyStatic() && support->IsBodyStaticOrKeyframed();
    }
  }
  arUpdateData.bEnableFootIK =
      !(actionState & 0xc0000) && !HasBit(actionState, 21) && !onMovingBody;
  ActorValueInfo *info = BSTSingletonImplicit_ActorValue_QInstance().pANIMATION_MULT;
  float value = actorValues.GetActorValue(*info);
  float speed = (value < 0.0f ? -value : value) * 0.01f;
  if (speed == 0.0f)
    speed = 1.0f;
  arUpdateData.fDeltaTime *= speed;
}
}   // namespace ns_Actor_ModifyAnimationUpdateData

// @f4 0x140dc5320  game/ai/Actor.cpp:30368
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_StartFlightActionEntry {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Layouts the shared headers do not carry yet.  // src: PDB 1.10.155

class BSPathingRequest;
class PathingRequestFlyAction;
class TESIdleForm;
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;


// bspathfinding/bspathingrequest.h: BSPathingStart  // src: PDB 1.10.155
struct BSPathingStart
{
    BSPathingLocation Location;        // 0x0
    float Tangent;                     // 0x30
};

// bspathfinding/bspathingrequest.h: BSPathingRequest  // src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();       // 0x0
    virtual unsigned int GetType();    // 0x8

    long uiRefCount;                   // 0x8
    BSPathingStart Start;              // 0x10
    BSPathingGoal Goal;                // 0x48
};

// bspathfinding/pathingrequestflyaction.h: PathingRequestFlyAction  // src: PDB 1.10.155
class PathingRequestFlyAction : public BSPathingRequest
{
public:
    char pad_098[0xc8];                // the flight parameters this entry point does not read
    int eActionType;                   // 0x160: DEFAULT_OBJECT
    TESObjectREFRHandle hTarget;       // 0x164
    NiPoint3 TargetLocation;           // 0x168
    const TESIdleForm* pFormEntry;     // 0x178
    const TESIdleForm* pFormAction;    // 0x180
    const TESIdleForm* pFormActionFailed;  // 0x188
    bool bDisableCollisionChecks;      // 0x190
    unsigned int uiTargetCollisionGroup;   // 0x194
};

// shared/formcomponents/tesidleform.h: TESIdleForm  // src: PDB 1.10.155
class TESIdleForm
{
public:
    char pad_000[0x50];
    BSFixedString AnimEventName;       // 0x50
};

// shared/forms/bgsdefaultobjectmanager.h: BGSDefaultObjectManager  // src: PDB 1.10.155
class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* pObjectArray[394];        // 0x20
};

// bssystem/bstsmartpointer.h: ActionInput  // src: PDB 1.10.155
struct Data
{
    Data() {}
    Data(float value) : fData(value) {}
    union
    {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

// shared/ai/action.h: ActionInput  // src: PDB 1.10.155
struct ActionInput
{
    void** vftable;                    // 0x0
    TESObjectREFR* spRef;              // 0x8
    TESObjectREFR* spTargetRef;        // 0x10
    BGSAction* pAction;                // 0x18
    int ePriority;                     // 0x20
    Data ActionData;        // 0x24
};

// shared/ai/action.h: ActionOutput  // src: PDB 1.10.155
struct ActionOutput
{
    BSFixedString AnimEvent;           // 0x0
    BSFixedString TargetAnimEvent;     // 0x8
    int iResult;                       // 0x10
    TESIdleForm* pSequence;            // 0x18
    const TESIdleForm* pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;      // 0x28
};

// shared/ai/action.h: BGSActionData  // src: PDB 1.10.155
struct BGSActionData : ActionInput, ActionOutput
{
    unsigned int uiFlags;              // 0x58
};

// shared/ai/action.h: TESActionData  // src: PDB 1.10.155
struct TESActionData : BGSActionData
{
};

// bssystem/bstsmartpointer.h: BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
template<> class BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        BSPathingRequest* request = pPtr;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
    }

    BSPathingRequest* operator->() const { return pPtr; }

    BSPathingRequest* pPtr;
};

extern "C" {
extern const float real_3f800000;                        // 1.0f
extern const float real_7f7fffff;                        // FLT_MAX
extern const unsigned char BGSActionData_vftable[];              // BGSActionData vftable
extern const unsigned char TESActionData_vftable[];              // TESActionData vftable
extern const float real_358637bd;                        // 0.000001f
extern const float real_3dcccccd;                        // 0.1f
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorMediator;                   // ActorMediator* pinstanceS

ActorMover* Actor_GetCurrentActorMover(Actor* apActor);               // Actor::GetCurrentActorMover  // src: PDB 1.10.155
void ActorMover_GetCurrentRequest(ActorMover* apMover, BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>* aspRequest); // ActorMover::GetCurrentRequest  // src: PDB 1.10.155
unsigned int PathingRequestFlyAction_GetClassType();                            // PathingRequestFlyAction::GetClassType  // src: PDB 1.10.155
void Actor_SetFlyState(Actor* apActor, int aeFlyState);      // Actor::SetFlyState  // src: PDB 1.10.155
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();                // BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, TESObjectREFR* pTargetRef, Data actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_operator_assign(BSFixedString* pString, const BSFixedString* apOther); // BSFixedString::operator=  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
float MovementUtils_ComputeHeadingFromVector(const NiPoint3* apVector);           // MovementUtils::ComputeHeadingFromVector  // src: PDB 1.10.155
float BSPathingGoal_GetZAngle(BSPathingGoal* apGoal, const NiPoint3& arPoint, float afMaxAbsAngle); // BSPathingGoal::GetZAngle  // src: PDB 1.10.155
void Actor_SetupGraphTweener(Actor* apActor, const NiPoint3* apLocation, const NiPoint3& apTargetOrient); // Actor::SetupGraphTweener  // src: PDB 1.10.155
void ActorMediator_DoAction(void* apMediator, BGSActionData* apData); // ActorMediator::DoAction  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
}

// Actor::StartFlightActionEntry  // src: PC_PDB_2019 0x140dc5320
extern "C" void Actor_StartFlightActionEntry(Actor* apActor)
{
    BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> sprequest;
    ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(apActor), &sprequest);
    if (sprequest.pPtr != nullptr)
    {
        if (sprequest->GetType() == PathingRequestFlyAction_GetClassType())
        {
            PathingRequestFlyAction* pFlyAction = (PathingRequestFlyAction*)sprequest.pPtr;
            Actor_SetFlyState(apActor, FLY_STATE_ACTION);                   // FLY_STATE_ACTION

            const int actionType = pFlyAction->eActionType;
            BGSDefaultObjectManager* defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

            TESActionData actionData;
            ActionInput_ctor(&actionData, 0, apActor,
                          (BGSAction*)defaults->pObjectArray[actionType],
                          nullptr, 0.0f);
            BSFixedString_ctor(&actionData.AnimEvent);
            BSFixedString_ctor(&actionData.TargetAnimEvent);
            actionData.iResult = 0;
            actionData.pSequence = nullptr;
            actionData.pAnimObjIdle = nullptr;
            actionData.vftable = (void**)TESActionData_vftable;
            actionData.uiSequenceIndex = 0;
            actionData.uiFlags = 0;
            BSFixedString_operator_assign(&actionData.AnimEvent, &pFlyAction->pFormEntry->AnimEventName);

            {
                NiPointer<TESObjectREFR> spflyActionTarget;
                const TESObjectREFRHandle& target = pFlyAction->hTarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, spflyActionTarget);

                TESObjectREFR* pTarget = spflyActionTarget.m_pObject;
                NiPoint3 vecToTarget;
                if (pTarget != nullptr)
                {
                    const __m128& vecDelta = _mm_sub_ps(pTarget->data.Location, apActor->data.Location);
                    float fZAngle = apActor->data.Location.z;
                    const float x = vecDelta.m128_f32[0];
                    const float y = vecDelta.m128_f32[1];
                    float fLength = sqrtf(x * x + y * y);
                    if (fLength > real_358637bd)
                    {
                        float fReciprocal = real_3f800000 / fLength;
                        vecToTarget.x = vecDelta.m128_f32[0] * fReciprocal;
                        vecToTarget.y = vecDelta.m128_f32[1] * fReciprocal;
                        vecToTarget.z = 0.0f * fReciprocal;
                        if (fLength > real_3dcccccd)
                            fZAngle = MovementUtils_ComputeHeadingFromVector(&vecToTarget);
                    }
                    else
                    {
                        vecToTarget.x = 0.0f;
                        vecToTarget.y = 0.0f;
                        vecToTarget.z = 0.0f;
                    }
                    Actor_SetupGraphTweener(apActor, &pTarget->data.Location, NiPoint3(0.0f, 0.0f, fZAngle));
                }
                else
                {
                    BSPathingGoal& goal = sprequest.pPtr->Goal;
                    const float angle = BSPathingGoal_GetZAngle(&goal, goal.Location.Location, real_7f7fffff);
                    Actor_SetupGraphTweener(apActor, &pFlyAction->TargetLocation, NiPoint3(0.0f, 0.0f, angle));
                }
                ActorMediator_DoAction((void*)BSTSingletonSDMBase_pinstanceS_ActorMediator, &actionData);
            }

            actionData.vftable = (void**)BGSActionData_vftable;
            BSFixedString_dtor(&actionData.TargetAnimEvent);
            BSFixedString_dtor(&actionData.AnimEvent);
            ActionInput_dtor(&actionData);
        }
    }
}
}   // namespace ns_Actor_StartFlightActionEntry
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140dc6c20  game/ai/Actor.cpp:6124
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace ns_StoreMovementDeltaDerivedInfoOnProcess {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct ActorMovementMethods {
  void *baseMethods[90];
  bool (*DoesFloat)(const Actor *);
};
extern void AIProcess_SetDesiredSpeed(AIProcess *self, float afSpeed);
extern void AIProcess_SetDirection(AIProcess *self, float afDirection);
extern void AIProcess_SetPitch(AIProcess *self, float afPitch);
extern void AIProcess_SetRoll(AIProcess *self, float afRoll);
extern void AIProcess_SetHeadingRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetPitchRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetRollRotationSpeed(AIProcess *self, float afRotationSpeed);
extern bool Actor_IsBeingRidden(const Actor *);
extern bool NiPoint3_IsOk(const NiPoint3 *);
extern const NiPoint3 NiPoint3_ZERO, WorldForwardS_Actor;
namespace MovementUtils {
float ComputeHeadingOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
float ComputePitchOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
} // namespace MovementUtils

inline bool isFlying(const Actor &actor) {
  return actor.nFlyState != 0 && actor.nFlyState != 5;
}
// src: PC_PDB_2019 0x140dc6c20
void StoreMovementDeltaDerivedInfoOnProcess(const Actor &arActor,
                                            float afTimeDelta,
                                            const NiPoint3 &arMoveDelta,
                                            const NiPoint3 &arAngleDelta) {
  AIProcess *process = arActor.pCurrentProcess;
  if (process && afTimeDelta > FLT_EPSILON) {
    NiPoint3 moveDelta = arMoveDelta;
    NiPoint3 angleDelta = arAngleDelta;
    if (!NiPoint3_IsOk(&moveDelta))
      moveDelta = NiPoint3_ZERO;
    if (!NiPoint3_IsOk(&angleDelta))
      angleDelta = NiPoint3_ZERO;
    float inverseTime = 1.0f / afTimeDelta;
    NiPoint3 deltaVec = moveDelta;
    float speed = deltaVec.UnitizeGetLength() * inverseTime;
    AIProcess_SetDesiredSpeed(process, speed);
    if (speed > 0)
      AIProcess_SetDirection(process, MovementUtils::ComputeHeadingOffsetBetweenVectors(
                                 WorldForwardS_Actor, deltaVec));
    if (!Actor_IsBeingRidden(&arActor) || isFlying(arActor) ||
        (*reinterpret_cast<const ActorMovementMethods *const *>(&arActor))
            ->DoesFloat(&arActor)) {
      AIProcess_SetPitch(process, MovementUtils::ComputePitchOffsetBetweenVectors(
                                 deltaVec, WorldForwardS_Actor));
      AIProcess_SetPitchRotationSpeed(process, angleDelta.x * inverseTime);
      if (isFlying(arActor))
        AIProcess_SetRollRotationSpeed(process, angleDelta.y * inverseTime);
    }
    AIProcess_SetRoll(process, 0);
    AIProcess_SetHeadingRotationSpeed(process, angleDelta.z * inverseTime);
  }
}
}   // namespace ns_StoreMovementDeltaDerivedInfoOnProcess
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")

// @f4 0x140dc8150  game/ai/Actor.cpp:14311
namespace ns_Actor_lambda_e91425d5_operator_call {
extern float real_3f800000;

class Actor
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual float unknown038(int mode, void* context);
    virtual void unknown040(void* context, float value);
};

struct Context
{
    uint8_t unknown000[0x58];
    Actor calculator;
};

struct Result
{
    float value;
};

struct Object
{
    Result* result;
    Context* context;
};

int Actor_lambda_e91425d5_operator_call(Object* object, void* arInfo)
{
    float value = object->context->calculator.unknown038(2, arInfo);
    object->result->value = value;
    if (0.0f > value)
    {
        float remainder = real_3f800000 - value;
        object->context->calculator.unknown040(arInfo, remainder);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_lambda_e91425d5_operator_call

// @f4 0x140dc82d0  game/ai/Actor.cpp:16650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_AdjustPosition {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float heading, float pitch, float roll, NiMatrix3& rotation);
}

namespace
{
    // src: PC_PDB_2019 0x140dc82d0
    void AdjustPosition(NiPoint3* __restrict apPosition, float afHeading, NiPoint3* __restrict apDelta, float aPitch)
    {
        NiMatrix3 rot;
        if (aPitch == 0.0f)
        {
            // Q14: Fill the perpendicular and vertical axes before the heading axis.
            float fSin;
            float fCos;
            DirectX_XMScalarSinCos(&fSin, &fCos, -afHeading);
            __m128 v = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
            _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(DirectX_g_XMNegateX, _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1))));
            _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
            _mm_store_ps(rot.m_pEntry[0].m_pt, v);
        }
        else
            MovementUtils::ComputeRotationFromEulerAngles(afHeading, aPitch, 0.0f, rot);

        const NiPoint3 result = rot * *apDelta;
        *apDelta = result;
        *apPosition += *apDelta;
    }
}


}   // namespace ns_AdjustPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140dc94a0  game/ai/Actor.cpp:21752
namespace ns_Actor_lambda_8485bb64_operator_call {
// src: PC_PDB_2019 0x140dc94a0
// A lambda in Game/AI/Actor.cpp: does the direction toward the requested speed, wrapped into the range of the
// direction it is compared with, lie within the tolerance of that direction?

extern float DEG_180_Actor;   // direction value whose range is [0, TWOPI_Actor] instead of [-pi, pi]
extern float TWOPI_Actor;   // 2 pi
extern float fSmallAngleS_Actor;   // tolerance

// Wraps a value into [afMin, afMax].
inline float WrapToRange(float afValue, float afMin, float afMax)
{
    if (afMax >= afMin)
    {
        if (afValue > afMax)
            afValue = fmodf(afValue - afMin, afMax - afMin) + afMin;
        else if (afValue < afMin)
            afValue = fmodf(afValue - afMin, afMax - afMin) + afMax;
    }
    return afValue;
}

struct DirectionMatchesFunctor
{
    bool operator()(const float& arDirectionToRequestedSpeed, float afDirectionC) const;
};

bool DirectionMatchesFunctor::operator()(const float& arDirectionToRequestedSpeed, float afDirectionC) const
{
    float fDirection;
    if (afDirectionC == DEG_180_Actor)
        fDirection = WrapToRange(arDirectionToRequestedSpeed, 0.0f, TWOPI_Actor);
    else
        fDirection = WrapToRange(arDirectionToRequestedSpeed, -3.1415927f, 3.1415927f);
    return fabsf(fDirection - afDirectionC) < fSmallAngleS_Actor;
}
}   // namespace ns_Actor_lambda_8485bb64_operator_call

// @f4 0x140dcc830  game/ai/Actor.cpp:29921
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("V10")
#pragma push_macro("V5")
namespace ns_Actor_lambda_efdc1428_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BGSProjectile {
public:
    int GetSoundLevelValue() const;
};

class Projectile : public TESObjectREFR {
public:
    unsigned char pad_0110[0x1a8 - 0x110];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    BGSProjectile *GetProjectileBase() const;
};

template <class T>
class NiPointer {
public:
    T *m_pObject;
};

class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;
    void SetLevels(int aiVisual, int aiSound) { sVisualLevel = (short)aiVisual; sSoundLevel = (short)aiSound; }
    short GetHighestLevel() const { return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel; }
};

struct DetectionData : DetectionFormulaData {
    NiPoint3 LastLocation;      // 0x74
    DetectionLevels Levels;     // 0x80
    int eSource;                // 0x84
};

class AiFormulas {
public:
    static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile &arProjectile, const NiPoint3 &arLocation,
                                                   float afTime, NiPoint3 &arProjectileLocation);
};

// Slots 74..228 are not in the shared Actor header yet; only GetEyeHeading (slot 229) is called here.
#define V5(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4();
#define V10(n) V5(n) virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); virtual void v##n##8(); virtual void v##n##9();
class ActorVirtuals : public Actor {
public:
    V10(08) V10(09) V10(10) V10(11) V10(12) V10(13) V10(14) V10(15)
    V10(16) V10(17) V10(18) V10(19) V10(20) V10(21) V10(22) V5(23)
    virtual float GetEyeHeading() const;
};

struct FindProjectile {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &htarget;
    NiPoint3 &actorHeadLocation;
    DetectionData &projectileDetectionData;
    ActorVirtuals *pObserver;
    Actor &arTarget;
    DetectionData &arDetectionData;
};

extern SettingT<GameSettingCollection> fDetectProjectileTime;
extern SettingT<GameSettingCollection> fDetectionViewCone;
extern SettingT<GameSettingCollection> iDetectEventLightLevelInterior;
extern SettingT<GameSettingCollection> iDetectEventLightLevelExterior;
extern float DEG_360_Actor;
extern float DEG_1_Actor;
extern float DEG_180_Actor;

extern NiAVObject *Actor_CalculateLOS_NiPoint3_2(Actor *, const NiPoint3 &, NiPoint3 &, float);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
extern float GetAngleDelta_BGSProcedureActivate(float, float);
extern float Actor_CalculateViewDelta(const Actor *, const NiPoint3 &);

static __forceinline bool CalculateLOS(Actor *apActor, TESObjectREFR *apTarget, const NiPoint3 &arLOSLocation, float afFOV)
{
    bool bresult = false;
    if (apTarget) {
        NiPoint3 hitLocation;
        NiAVObject *pobject = Actor_CalculateLOS_NiPoint3_2(apActor, arLOSLocation, hitLocation, afFOV);
        if (!pobject || TESObjectREFR_FindReferenceFor3D(pobject) == apTarget)
            bresult = true;
    }
    return bresult;
}

static __forceinline float CalculateViewDelta(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    NiPoint3 vec = arPoint - apActor->data.Location;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    return fabsf(GetAngleDelta_BGSProcedureActivate(apActor->GetEyeHeading(), NiPoint3_GetZAngleFromVector(&vec)));
}

static __forceinline bool IsInViewCone(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    float fviewCone = fDetectionViewCone.uValue.f * DEG_1_Actor;
    return CalculateViewDelta(apActor, arPoint) < fviewCone * 0.5f;
}

template <class T> static __forceinline T BSMax(T a, T b) { return a > b ? a : b; }

static inline float SqrDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    NiPoint3 d = a - b;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

// <lambda_efdc14287c8bf08b2b51cbb05a886515>::operator()
// src: PC_PDB_2019 0x140dcc830
int Actor_lambda_efdc1428_operator_call(FindProjectile *self, const NiPointer<Projectile> &aspProjectile)
{
    if (aspProjectile.m_pObject && aspProjectile.m_pObject->hShooter.iBits == self->htarget.iBits) {
        NiPoint3 projectileLocation;
        CombatUtilities::CalculateClosestProjectileLocation(*aspProjectile.m_pObject, self->actorHeadLocation,
                                                            fDetectProjectileTime.uValue.f, projectileLocation);
        float fdistanceSq = SqrDistance(self->actorHeadLocation, projectileLocation);
        if (fdistanceSq < self->projectileDetectionData.fVisualDetectionDistance *
                          self->projectileDetectionData.fVisualDetectionDistance) {
            self->projectileDetectionData.b360LOS =
                CalculateLOS(self->pObserver, aspProjectile.m_pObject, projectileLocation, DEG_360_Actor);
            self->projectileDetectionData.bLOS = self->projectileDetectionData.b360LOS &&
                IsInViewCone(self->pObserver, projectileLocation);
            self->projectileDetectionData.fTargetDistance = sqrtf(fdistanceSq);
            self->projectileDetectionData.fModifiedLightLevel =
                (float)(self->projectileDetectionData.bExterior ? iDetectEventLightLevelExterior.uValue.i
                                                                : iDetectEventLightLevelInterior.uValue.i);
            self->projectileDetectionData.iTargetActionSound =
                aspProjectile.m_pObject->GetProjectileBase()->GetSoundLevelValue();
            AiFormulas::CalculateDetectionEventFormula(self->projectileDetectionData);
            if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f ||
                self->projectileDetectionData.fSoundDetectionLevel > 0.0f) {
                if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f) {
                    float fviewCone = DEG_180_Actor;
                    if (Actor_CalculateViewDelta(self->pObserver, self->arTarget.data.Location) >= fviewCone * 0.5f) {
                        self->projectileDetectionData.fSoundDetectionLevel =
                            BSMax(self->projectileDetectionData.fSoundDetectionLevel,
                                  self->projectileDetectionData.fVisualDetectionLevel);
                        self->projectileDetectionData.fVisualDetectionLevel = 0.0f;
                    }
                }
                self->arDetectionData.Levels.SetLevels(
                    self->projectileDetectionData.fVisualDetectionLevel > 0.0f ? 0 : -1000,
                    self->projectileDetectionData.fSoundDetectionLevel > 0.0f ? 0 : -1000);
                self->arDetectionData.eSource = 1;
                self->arDetectionData.LastLocation = self->arTarget.data.Location;
            }
        }
    }
    return self->arDetectionData.Levels.GetHighestLevel() >= 0;
}
}   // namespace ns_Actor_lambda_efdc1428_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("V10")
#pragma pop_macro("V5")

// @f4 0x140dccfe0  game/ai/Actor.cpp:33781
extern unsigned char fShouldersUnderwaterThreshold_uValue_str[];
extern unsigned char fJumpFallHeightMin_uValue_str[];
extern unsigned char fJumpFallHeightExponent_uValue_str[];
extern unsigned char fJumpFallHeightMult_uValue_str[];
extern unsigned char fJumpFallHeightMinNPC_uValue_str[];
extern unsigned char fJumpFallHeightExponentNPC_uValue_str[];
extern unsigned char fJumpFallHeightMultNPC_uValue_str[];
extern unsigned char TESObjectREFR_pPlayerRefr[];
void BGSEntryPoint_HandleEntryPoint(int, __int64, __int64);
float Actor_IsPointDeepUnderWater(float, __int64, __int64, int);
float powf_2(float, float);

float CalcFallingDamage(__int64 arActor, float afFallDistance, float afMinFallHeightMult)
{
    float v1005;
    float v1006;
    __int64 v1007;
    float v1008;
    float v_lh1;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    float v1012;
    float pointDeepUnderWater;
    float v1027;
    float v1028;
    float v1029;
    float v1030;
    float v1031;
    float v1032;
    float v1033;
    float v1034;
    float powf;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    v1005 = (float)((float)0);
    v1006 = (float)((float)(afFallDistance));
    v1007 = (__int64)((__int64)(arActor));
    v1008 = (float)((float)(afMinFallHeightMult));
    v_lh1 = (float)(v1005);
    if (!(v1006 <= v1005)) {
        v1009 = (__int64)(*(__int64*)((char*)((__int64)(arActor)) + 184));
        v1010 = (__int64)((__int64)(arActor) + (__int64)208);
        v1011 = (unsigned int)((unsigned int)0);
        v1012 = (float)((float)(*(float*)fShouldersUnderwaterThreshold_uValue_str));
        pointDeepUnderWater = (float)Actor_IsPointDeepUnderWater((float)(v1005), (__int64)(v1010), (__int64)(v1009), (int)((int)(v1011)));
        if (!(pointDeepUnderWater >= v1012)) {
            if (v1007 == (__int64)(*(__int64*)TESObjectREFR_pPlayerRefr)) {
                v1027 = (float)((float)(*(float*)fJumpFallHeightMin_uValue_str));
                v1028 = (float)((float)(*(float*)fJumpFallHeightMult_uValue_str));
                v1029 = (float)((float)(*(float*)fJumpFallHeightExponent_uValue_str));
            } else {
                v1027 = (float)((float)(*(float*)fJumpFallHeightMinNPC_uValue_str));
                v1028 = (float)((float)(*(float*)fJumpFallHeightMultNPC_uValue_str));
                v1029 = (float)((float)(*(float*)fJumpFallHeightExponentNPC_uValue_str));
            }
            v1030 = (float)(v1027 * v1008);
            if (!(v1006 <= v1030)) {
                v1031 = (float)(v1006 - v1030);
                v1032 = (float)(v1031 * v1028);
                v1033 = (float)(v1029);
                v1034 = (float)(v1032);
                powf = (float)powf_2((float)(v1034), (float)(v1033));
                v1048 = (__int64)((__int64)&v_lh1);
                v1049 = (__int64)(v1007);
                v1050 = (unsigned int)((int)58);
                v_lh1 = (float)(powf);
                BGSEntryPoint_HandleEntryPoint((int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048));
            }
        }
    }
    v1005 = (float)(v_lh1);
    return (float)(v1005);
}

// @f4 0x140dcd290  game/ai/Actor.cpp:34251
namespace ns_ValidateVendorFaction {


struct FACTION_VENDOR_DATA
{
	unsigned short VendorValues_iStartHour;
	unsigned short VendorValues_iEndHour;
	unsigned int VendorValues_iLocationRadius;
	unsigned char pad08[8];
	PackageLocation* pVendorLocation;
};

class TESFaction
{
public:
	bool IsVendor() const { return (uiFlags >> 14) & 1; }

	unsigned char pad00[0x58];
	unsigned int uiFlags;
	unsigned char pad5c[0xa8 - 0x5c];
	FACTION_VENDOR_DATA VendorData;
	TESCondition* pVendorConditions;
};

// The current game hour (0-24).
extern float AIProcess_fCurrentGameHour;

namespace
{
	// src: PC_PDB_2019 0x140dcd290
	bool ValidateVendorFaction(Actor& arActor, TESFaction* apFaction)
	{
		if (!apFaction || !apFaction->IsVendor())
		{
			return false;
		}
		const FACTION_VENDOR_DATA* vendorData = &apFaction->VendorData;
		if (!vendorData || AIProcess_fCurrentGameHour <= vendorData->VendorValues_iStartHour || AIProcess_fCurrentGameHour >= apFaction->VendorData.VendorValues_iEndHour)
		{
			return false;
		}
		if (apFaction->pVendorConditions && !apFaction->pVendorConditions->IsTrue(&arActor, &arActor))
		{
			return false;
		}
		PackageLocation* location = vendorData->pVendorLocation;
		if (location)
		{
			return location->IsAtLocation(&arActor, apFaction->VendorData.VendorValues_iLocationRadius);
		}
		return true;
	}
}
}   // namespace ns_ValidateVendorFaction

// @f4 0x140dd1830  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_8485bb64 {
extern const float TWOPI_Actor;
extern const float real_40490fdb;
extern const float real_c0490fdb;
extern const float real_40c90fdb;
extern const float DEG_180_Actor;
extern const float fSmallAngleS_Actor;

extern "C" float fmodf(float value, float divisor);

struct Entry
{
    float angle;
    uint32_t unk04;
};

struct Array
{
    Entry* entries;
    uint64_t unk08;
    uint32_t count;
};


uint32_t Find_lambda_8485bb64(Array* arArray, const float* arValue, uint32_t aiStartIndex)
{
    uint32_t best = (uint32_t)-1;
    uint32_t count = arArray->count;

    if (aiStartIndex < count)
    {
        const float period = TWOPI_Actor;
        const float pi = real_40490fdb;
        const float negPi = real_c0490fdb;
        const float twoPi = real_40c90fdb;
        const float zero = 0.0f;
        const float sentinel = DEG_180_Actor;
        const float tolerance = fSmallAngleS_Actor;

        for (uint32_t index = aiStartIndex; index < count; ++index)
        {
            if (best != (uint32_t)-1)
                break;

            float reference = *arValue;
            float value = arArray->entries[index].angle;
            float wrapped;

            wrapped = value;

            if (reference == sentinel)
            {
                if (period >= zero)
                {
                    if (value > period)
                        wrapped = fmodf(value, period);
                    else if (value >= zero)
                        wrapped = value;
                    else
                        wrapped = fmodf(value, period) + period;
                }
            }
            else
            {
                if (value > pi)
                    wrapped = fmodf(value - negPi, twoPi) - pi;
                else if (value >= negPi)
                    wrapped = value;
                else
                    wrapped = fmodf(value - negPi, twoPi) + pi;
            }

            float difference = wrapped - reference;
            float magnitude = fabs(difference);
            if (tolerance > magnitude)
                best = index;
        }
    }

    return best;
}
}   // namespace ns_Find_lambda_8485bb64

// @f4 0x140dda3f0  game/ai/ProcessLists.h:413
namespace ns_ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor {
// src: PC_PDB_2019 0x140dda3f0
namespace {

extern float fAIHorseSearchDistance_uValue_str;

struct HandleRefObject {
    void** vtable;
    long refCount;
};
struct SubObject { void** vtable; };
struct Actor {
    unsigned char pad00[0x20];
    HandleRefObject refObject;   // vtable +0x20, refCount +0x28
    unsigned char pad30[0x20];
    SubObject factions;          // +0x50
    unsigned char pad58[0x3e4];
    unsigned int flags43c;
};
struct NiPointerActor { Actor* ptr; };
struct BGSDefaultObjectManager { unsigned char pad00[0x660]; void* horseForm; };
struct Visitor { Actor* pActor; Actor* pHorse; bool bSteal; };
struct ProcessLists {
    unsigned char pad00[0x40];
    unsigned int* handles;
    unsigned char pad48[8];
    unsigned int count;
};

extern "C" {
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointerActor* out);
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
float TESObjectREFR_GetDistanceSqFromReference(const void* self, const void* other, bool a, bool b, bool c);
bool TESObjectREFR_IsAnOwner(const void* self, const void* other, bool a, bool b);
bool Actor_IsBeingRidden(const void* self);
}

inline bool IsInFaction(SubObject* self, void* form, bool check)
{
    return ((bool (__fastcall *)(SubObject*, void*, bool))self->vtable[1])(self, form, check);
}

} // namespace

// src: PC_PDB_2019 0x140dda3f0
void ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor(ProcessLists* self, Visitor* aVisitor)
{
    bool bResult = true;
    unsigned int index = 0;
    if (index >= self->count)
        return;
    do
    {
        if (!bResult)
            break;
        bResult = true;
        unsigned int raw = self->handles[index];
        unsigned int handle = raw;
        NiPointerActor candidate;
        candidate.ptr = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &candidate);
        Actor* pCandidate = candidate.ptr;
        if (pCandidate)
        {
            Actor* pActor = pCandidate;
            BGSDefaultObjectManager* manager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            if (IsInFaction(&pActor->factions, manager->horseForm, false))
            {
                if (!Actor_IsBeingRidden(pActor))
                {
                    float fLimit = fAIHorseSearchDistance_uValue_str;
                    float fDistanceSq = TESObjectREFR_GetDistanceSqFromReference(pActor, aVisitor->pActor, false, false, bResult);
                    if (fDistanceSq <= fLimit * fLimit)
                    {
                        if (!((unsigned char)(pActor->flags43c >> 3) & (unsigned char)bResult))
                        {
                            if (aVisitor->bSteal || TESObjectREFR_IsAnOwner(pActor, aVisitor->pActor, bResult, bResult))
                            {
                                aVisitor->pHorse = pCandidate;
                                bResult = false;
                            }
                        }
                    }
                }
            }
            HandleRefObject* ref = &pActor->refObject;
            long remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                reinterpret_cast<TESObjectREFR*>(ref)->GetFormComponentType();
        }
        ++index;
    } while (index < self->count);
}
}   // namespace ns_ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor

// @f4 0x140de60a0  game/ai/Actor.cpp:23645
namespace ns_FindHorsetoRideFunctor_operator_call {
struct Actor;

// A reference-counted handle object; the virtual slot after the destructor frees the owner.
class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	volatile long	m_uiRefCount;	// 0x08
	long			unk0C;
};

// The keyword interface a form exposes; HasKeyword is its second virtual slot.
struct IKeywordFormBase
{
	virtual ~IKeywordFormBase();
	virtual bool HasKeyword(const BGSKeyword *keyword, void *unk);
};

struct Actor
{
	char				unk00[0x20];		// 0x000
	BSHandleRefObject	handleRefObject;	// 0x020
	char				unk30[0x20];		// 0x030
	IKeywordFormBase	keywordForm;		// 0x050
	char				unk58[0x3E4];		// 0x058
	uint32_t			uiFlags;			// 0x43C
};

// The collection of default objects (keyword 200 is the horse keyword).
struct BGSDefaultObjectManager
{
	char			unk00[0x20];		// 0x000
	BGSKeyword *	pObjectArray[256];	// 0x020
};

struct BSUntypedPointerHandle_21_5
{
	uint32_t	value;
};

struct BSPointerHandle
{
	BSUntypedPointerHandle_21_5	handle;
};

struct ActorSmartPointer
{
	Actor *	m_pObject;
};

struct FindHorsetoRideFunctor
{
	Actor *	pActor;		// 0x00
	Actor *	pHorse;		// 0x08
	bool	bSteal;		// 0x10

	// src: PC_PDB_2019 0x140de60a0
	bool operator()(BSPointerHandle *ahActor);
};

extern float fAIHorseSearchDistance_uValue_str;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle *ahActor, ActorSmartPointer *out);
BGSDefaultObjectManager *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void);
float TESObjectREFR_GetDistanceSqFromReference(Actor *reference, Actor *other, bool arg2, bool arg3, bool arg4);
bool TESObjectREFR_IsAnOwner(Actor *reference, Actor *other, bool arg2, bool arg3);
bool Actor_IsBeingRidden(Actor *actor);

bool FindHorsetoRideFunctor::operator()(BSPointerHandle *ahActor)
{
	bool	result = true;
	ActorSmartPointer spactor;

	spactor.m_pObject = nullptr;
	BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);

	Actor *m_pObject = spactor.m_pObject;
	if (m_pObject != nullptr)
	{
		BGSDefaultObjectManager *v5 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
		if (m_pObject->keywordForm.HasKeyword(v5->pObjectArray[200], nullptr)
			&& !Actor_IsBeingRidden(m_pObject))
		{
			float f = fAIHorseSearchDistance_uValue_str;
			if (TESObjectREFR_GetDistanceSqFromReference(m_pObject, this->pActor, false, false, true) <= (float)(f * f)
				&& (((unsigned char)(m_pObject->uiFlags >> 3)) & 1) == 0
				&& (this->bSteal || TESObjectREFR_IsAnOwner(m_pObject, this->pActor, true, true)))
			{
				this->pHorse = m_pObject;
				result = false;
			}
		}

		BSHandleRefObject *pHandleRef = &m_pObject->handleRefObject;
		if ((_InterlockedDecrement(&pHandleRef->m_uiRefCount) & 0x3FF) == 0)
			pHandleRef->DeleteThis();
	}

	return result;
}
}   // namespace ns_FindHorsetoRideFunctor_operator_call

// @f4 0x140de6400  game/ai/Actor.cpp:36463
namespace ns_GetClothingValueVisitor_operator_call {

struct BGSInventoryItem
{
    TESForm* pObject;
    void* pInstanceData;
};

struct GetClothingValueVisitor
{
    float fBaseValue;
    float fScale;
    float fAddition;
};

extern float real_3f800000;
float ExtraDataList_GetHealthPerc(ExtraDataList*);
void* BGSInventoryItem_GetInstanceData(void*, int);
int32_t TESValueForm_GetFormValue(void*, const void*);
float GamePlayFormulas_CalculateItemValue(float, float);

int GetClothingValueVisitor_operator_call(GetClothingValueVisitor* self, const BGSInventoryItem* arItem)
{
    if (arItem->pObject && arItem->pObject->cFormType == 0x1d)
    {
        void* pInstanceData = arItem->pInstanceData;
        ExtraDataList* pExtraData = *(ExtraDataList**)((uint8_t*)pInstanceData + 0x18);
        float healthPerc = ExtraDataList_GetHealthPerc(pExtraData);
        float maxHealthPerc = real_3f800000;
        if (healthPerc <= maxHealthPerc)
            healthPerc = maxHealthPerc;

        TESForm* form = arItem->pObject;
        void* instanceData = BGSInventoryItem_GetInstanceData((void*)arItem, 0);
        int32_t formValue = TESValueForm_GetFormValue(form, instanceData);
        float itemValue = GamePlayFormulas_CalculateItemValue((float)formValue, healthPerc);

        float scaledValue = itemValue * 10.0f;
        int32_t value = (int32_t)scaledValue;
        float fraction = scaledValue - (float)value;
        value += fraction >= 0.5f ? 1 : 0;

        self->fBaseValue = (float)value * 0.1f * self->fScale + self->fAddition + self->fBaseValue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_GetClothingValueVisitor_operator_call

// @f4 0x140dec130  bspathfinding/MovementDefines.h:145
namespace ns_Movement_MaxSpeeds_ModifyRunTranslationSpeeds {
struct MaxSpeeds {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    void ModifyRunTranslationSpeeds(float scale);
};

void MaxSpeeds::ModifyRunTranslationSpeeds(float afMultiplier)
{
    if (afMultiplier < 0.0f)
        return;

    float value = afMultiplier * unk08;
    if (value > unk04)
        unk08 = value;
    else
        unk08 = unk04;

    value = afMultiplier * unk18;
    if (value > unk14)
        unk18 = value;
    else
        unk18 = unk14;

    value = afMultiplier * unk28;
    if (value > unk24)
        unk28 = value;
    else
        unk28 = unk24;

    value = afMultiplier * unk38;
    if (value > unk34)
        unk38 = value;
    else
        unk38 = unk34;
}
}   // namespace ns_Movement_MaxSpeeds_ModifyRunTranslationSpeeds
