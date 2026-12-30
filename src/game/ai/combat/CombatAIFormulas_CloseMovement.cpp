// Functions of game/ai/combat/CombatAIFormulas_CloseMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NiTFlags.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "BSTEventSink.h"
#include "ActorState.h"
#include "shared/BGSObjectInstance.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSLocation.h"
#include "Actor.h"
#include "types/CombatAIFormulas.h"
#include "BSTEventSource.h"

// @f4 0x14123bfe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_CloseMovement_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_CloseMovement_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_3917b636_operator_call

// @f4 0x14123c030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_CloseMovement_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAIFormulas_CloseMovement_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_4b841932_operator_call

// @f4 0x14123c080  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:73
namespace ns_CombatAIFormulas_CalcAdvanceRanges {
class TESFile;
class CombatController;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};


class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSTransformDeltaEvent;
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
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                  // +30
    unsigned uiRegisteredEvents;                                      // +38
    unsigned uiModifiedCount;                                         // +3C
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
};

// Member types inferred from the inventory and equipment constructors and their save routines.
class CombatInventoryItem;
template<class T> class NiPointer { T* m_pObject; };
class CombatEquipment
{
    BSTArray<NiPointer<CombatInventoryItem> > items; // name inferred
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
    float fUnknown20; // meaning unknown
    float fUnknown24; // meaning unknown
    uint16_t uiUnknown28; // meaning unknown
};

class CombatInventory
{
public:
    CombatController* pController; // name inferred
    BSTArray<NiPointer<CombatInventoryItem> > itemsByCategory[7]; // constructor initializes seven arrays
    BSTArray<BGSObjectInstance> uiUnknownB0; // meaning unknown
    BSTArray<TESForm*> uiUnknownC8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    BSTHashMap<BGSObjectInstance, unsigned> uiUnknownE8; // meaning unknown
    BSTArray<BGSObjectInstance> uiUnknown118; // meaning unknown
    CombatEquipment uiUnknown130; // meaning unknown
    CombatEquipment uiUnknown160; // meaning unknown
    BSTArray<class TimedItem> uiUnknown190; // meaning unknown
    AITimer uiUnknown1A8; // meaning unknown
    float fUnknown1B0; // meaning unknown
    float fUnknown1B4; // meaning unknown
    float fUnknown1B8; // meaning unknown
    float fUnknown1BC; // meaning unknown
    float fUnknown1C0; // meaning unknown
    float fUnknown1C4; // meaning unknown
    float fUnknown1C8; // meaning unknown
    float fUnknown1CC; // meaning unknown
    float fUnknown1D0; // meaning unknown
    float fUnknown1D4; // meaning unknown
    float fUnknown1D8; // meaning unknown
    float fUnknown1DC; // meaning unknown
};

class AITimeStamp
{
public:
    AITimeStamp(float afTime) : fTimeStamp(afTime) {}
    float fTimeStamp;
};

class CombatState
{
public:
    uint64_t uiUnknown0;    // meaning unknown
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint32_t uiUnknown58;   // meaning unknown
    AITimeStamp kLastAttackedTimestamp;  // +5C (name from the local this function reads it into)
};

class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    CombatRange& operator=(const CombatRange& arRange)
    {
        fMinRange = arRange.fMinRange;
        fMaxRange = arRange.fMaxRange;
        return *this;
    }
    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

class CombatAIFormulas
{
public:
    static void CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange);
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float Interpolate(float afValue, float afMin, float afMid, float afMax);
};

extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult;
extern SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold;
extern float real_ff7fffff;  // default time stamp when there is no combat controller
extern float AITimer_fTimer;  // current AI time

// Not bound in the symbol map: CombatAIFormulas::CalcDefensiveMult and
// CombatUtilities::CalculateAttackRange.
float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);
float CombatUtilities_CalculateAttackRange(Actor* apTarget, Actor* apActor);

// src: PC_PDB_2019 0x14123c080
void CombatAIFormulas::CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange)
{
    float fOffensiveMult = CalcModifiedOffensiveMult(apActor);
    float fDefensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
        fDefensiveMult *= fCombatAdvanceRadiusStaggerMult.uValue.f;
    float fMult = fDefensiveMult - fOffensiveMult;

    float fMinRange = Interpolate(fMult, fCombatAdvanceInnerRadiusMin.uValue.f,
        fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceInnerRadiusMax.uValue.f);
    float fMaxRange = Interpolate(fMult, fCombatAdvanceOuterRadiusMin.uValue.f,
        fCombatAdvanceOuterRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMax.uValue.f);
    arRange.fMinRange = fMinRange;
    arRange.fMaxRange = fMaxRange;

    if (fMult > 0.0f)
    {
        float fRangeOffset = 0.0f;
        if (apActor->pCombatController)
            fRangeOffset = apActor->pCombatController->pCombatInventory->fUnknown1B4;

        float fAttackRange = CombatUtilities_CalculateAttackRange(apTarget, apActor);
        AITimeStamp flastAttackedTimestamp = apActor->pCombatController
            ? apActor->pCombatController->pCombatState->kLastAttackedTimestamp
            : AITimeStamp(real_ff7fffff);

        if (fAttackRange > arRange.fMinRange + fRangeOffset
            || fRangeOffset > arRange.fMinRange + fAttackRange
            || AITimer_fTimer - flastAttackedTimestamp.fTimeStamp > fCombatAdvanceLastAttackedThreshold.uValue.f)
        {
            arRange = CombatRange(fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMid.uValue.f);
        }
    }
}
}   // namespace ns_CombatAIFormulas_CalcAdvanceRanges

// @f4 0x14123c1f0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:104
namespace ns_CombatAIFormulas_CalcFallbackChance {
extern "C" {
    extern float fCombatFallbackChanceMax_uValue_str;
    extern float fCombatFallbackChanceMin_uValue_str;
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    void* Actor_GetCombatStyle();
}

struct Actor_GetCombatStyle_Result {
    uint64_t unk00;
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
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void CombatAIFormulas_CalcFallbackChance(float apActor, float b, float c, float d) {
    Actor_GetCombatStyle_Result* result = static_cast<Actor_GetCombatStyle_Result*>(Actor_GetCombatStyle());
    float factor_05 = fCombatFallbackChanceMax_uValue_str;
    float factor_unknown = fCombatFallbackChanceMin_uValue_str;
    float val_from_rax = result->unk80;

    CombatAIFormulas_Interpolate(val_from_rax, factor_unknown, factor_05);
}
}   // namespace ns_CombatAIFormulas_CalcFallbackChance

// @f4 0x14123c220  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:115
namespace ns_CombatAIFormulas_CalcFallbackDistance {
class Actor;
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float Actor_GetRadius(void* self);
extern "C" float fCombatFallbackDistanceMax_uValue_str;
extern "C" float fCombatFallbackDistanceMin_uValue_str;
extern "C" float real_40000000;

extern "C" float CombatAIFormulas_CalcFallbackDistance(Actor* apActor)
{
    void* obj = Actor_GetCombatStyle(apActor);
    float xmm6 = CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x80), fCombatFallbackDistanceMin_uValue_str, fCombatFallbackDistanceMax_uValue_str);
    float xmm0 = Actor_GetRadius(apActor) * real_40000000;
    if (xmm6 > xmm0) {
        xmm0 = xmm6;
    }
    return xmm0;
}
}   // namespace ns_CombatAIFormulas_CalcFallbackDistance

// @f4 0x14123c280  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:127
namespace ns_CombatAIFormulas_CalcFallbackWaitTime {
extern "C" {
    extern float fCombatFallbackWaitTimeMax_uValue_str;
    extern float fCombatFallbackWaitTimeMin_uValue_str;
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    void* Actor_GetCombatStyle();
}

struct Actor_GetCombatStyle_Result {
    uint64_t unk00;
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
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void CombatAIFormulas_CalcFallbackWaitTime(float apActor, float b, float c, float d) {
    Actor_GetCombatStyle_Result* result = static_cast<Actor_GetCombatStyle_Result*>(Actor_GetCombatStyle());
    float factor_05 = fCombatFallbackWaitTimeMax_uValue_str;
    float factor_unknown = fCombatFallbackWaitTimeMin_uValue_str;
    float val_from_rax = result->unk80;

    CombatAIFormulas_Interpolate(val_from_rax, factor_unknown, factor_05);
}
}   // namespace ns_CombatAIFormulas_CalcFallbackWaitTime

// @f4 0x14123c2b0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:140

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatCircleChanceMin_uValue_str;
extern float fCombatCircleChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x7C of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatCircleChanceMin_uValue_str and fCombatCircleChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcCircleChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x7C), fCombatCircleChanceMin_uValue_str, fCombatCircleChanceMax_uValue_str);
}


// @f4 0x14123c400  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:177
// Same code as 0x14007b910 (matched). Original name unknown.

extern float fCombatBackoffChance_uValue_str;

float CombatAIFormulas_CalcBackoffChance()
{
    return fCombatBackoffChance_uValue_str;
}

// @f4 0x14123c410  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:185

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatCircleDistantChanceMin_uValue_str;
extern float fCombatCircleDistantChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x7C of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatCircleDistantChanceMin_uValue_str and fCombatCircleDistantChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcCircleDistantChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x7C), fCombatCircleDistantChanceMin_uValue_str, fCombatCircleDistantChanceMax_uValue_str);
}


// @f4 0x14123c440  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:198
namespace ns_CombatAIFormulas_CalcFlankDistance {
extern float fCombatFlankingDistanceMax_uValue_str;
extern float fCombatFlankingDistanceMin_uValue_str;
extern float fCombatFlankingVarianceMax_uValue_str;
extern float fCombatFlankingVarianceMin_uValue_str;
extern float real_3f800000;

struct Settings
{
    char pad00[0x84];
    float first;            // 0x84
    char pad88[0x1c];
    float second;           // 0xa4
};

Settings* Actor_GetCombatStyle();
float CombatAIFormulas_Interpolate(float a, float b, float c);
float BSRandom_Float(float a, float b);

float CombatAIFormulas_CalcFlankDistance()
{
    Settings* settings = Actor_GetCombatStyle();
    float a = CombatAIFormulas_Interpolate(settings->first, fCombatFlankingDistanceMin_uValue_str, fCombatFlankingDistanceMax_uValue_str);
    float b = CombatAIFormulas_Interpolate(settings->second, fCombatFlankingVarianceMin_uValue_str, fCombatFlankingVarianceMax_uValue_str);
    return (BSRandom_Float(-b, b) + real_3f800000) * a;
}
}   // namespace ns_CombatAIFormulas_CalcFlankDistance

// @f4 0x14123c4d0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:212
extern "C" const float fCombatFlankingDistractChanceMax_uValue_str;
extern "C" const float fCombatFlankingDistractChanceMin_uValue_str;
extern "C" const float fCombatFlankingDistractTargetLifeTimeMax_uValue_str;
extern "C" const float fCombatFlankingDistractTargetLifeTimeMin_uValue_str;

struct ValueSource {
    virtual void Slot0();
    virtual float GetValue(void* context);
};

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ValueSource source;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* current;
};

struct Scaler {
    float CombatAIFormulas_CalcDistractChance(Target* target);
};

float Actor_GetDamagePerSecond(Scaler* self, Target* target);
Context* BSTSingletonImplicit_ActorValue_QInstance();
float MapRangeClamped(float value, float a, float b, float c, float d);

float Scaler::CombatAIFormulas_CalcDistractChance(Target* target)
{
    float scale = Actor_GetDamagePerSecond(this, target);
    Context* ctx = BSTSingletonImplicit_ActorValue_QInstance();
    float value = target->source.GetValue(ctx->current);
    return MapRangeClamped(value / scale, fCombatFlankingDistractTargetLifeTimeMin_uValue_str, fCombatFlankingDistractTargetLifeTimeMax_uValue_str, fCombatFlankingDistractChanceMin_uValue_str, fCombatFlankingDistractChanceMax_uValue_str);
}

// @f4 0x14123c540  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:225
class TESCombatStyle
{
public:
    char pad00[0x84];
    float fDistractMin;
    char pad88[0x1c];
    float fDistractVariance;
};


float LerpByFactor(float value, float min, float max);
extern "C" float BSRandom_Float(float min, float max);

extern const float fCombatFlankingDistractDistanceMax_uValue_str;
extern const float fCombatFlankingDistractDistanceMin_uValue_str;
extern const float fCombatFlankingVarianceMax_uValue_str;
extern const float fCombatFlankingVarianceMin_uValue_str;
extern const float real_3f800000;

// src: PC_PDB_2019 0x14123c540
float CombatAIFormulas::CalcDistractDistance(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* style = apActor->GetCombatStyle();
    float base = LerpByFactor(style->fDistractMin, fCombatFlankingDistractDistanceMin_uValue_str, fCombatFlankingDistractDistanceMax_uValue_str);
    float spread = LerpByFactor(style->fDistractVariance, fCombatFlankingVarianceMin_uValue_str, fCombatFlankingVarianceMax_uValue_str);
    base *= BSRandom_Float(-spread, spread) + real_3f800000;
    return apTarget->GetRadius() + base;
}

// @f4 0x14123c5e0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:240

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatFlankingStalkTimeMin_uValue_str;
extern float fCombatFlankingStalkTimeMax_uValue_str;

// src: reasoned name (passes the float at offset 0x88 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatFlankingStalkTimeMin_uValue_str and fCombatFlankingStalkTimeMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcStalkTime(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x88), fCombatFlankingStalkTimeMin_uValue_str, fCombatFlankingStalkTimeMax_uValue_str);
}


// @f4 0x14123c610  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:252
namespace ns_CombatAIFormulas_CalcChargeDistance {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatChargingDistanceMin_uValue_str;
extern float fCombatChargingDistanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0x8C of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatChargingDistanceMin_uValue_str and fCombatChargingDistanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcChargeDistance(void* apActor)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(apActor) + 0x8C), fCombatChargingDistanceMin_uValue_str, fCombatChargingDistanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcChargeDistance

// @f4 0x14123c640  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:263
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcFlipThrowProbability(void* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    float v2 = *reinterpret_cast<float*>((combatStyle + 0x90));
    return v2;
}

// @f4 0x14123c660  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:271

class Actor;
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas::CalcSprintChargeProbability(Actor* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    float v2 = *reinterpret_cast<float*>((combatStyle + 0x94));
    return v2;
}


// @f4 0x14123c680  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:279

class Actor;
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas::CalcSideswipeProbability(Actor* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    float v2 = *reinterpret_cast<float*>((combatStyle + 0x98));
    return v2;
}


// @f4 0x14123c6a0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:288

class Actor;
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas::CalcDisengageProbability(Actor* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    float v2 = *reinterpret_cast<float*>((combatStyle + 0x9C));
    return v2;
}


// @f4 0x14123c6c0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:296
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t CombatAIFormulas_CalcThrowMaxTargets(void* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((combatStyle + 0xA0));
    return v2;
}

// @f4 0x14123c6e0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:305
extern float fCombatChargingRelentDistancePadding_uValue_str;  // src: reasoned


// src: PC_PDB_2019 0x14123c6e0 (Actor::GetActorWidthOrRefDiameter, address-bound)
float Actor_GetWidth(Actor* apActor);


// src: PC_PDB_2019 0x14123c6e0
float CombatAIFormulas::CalcRelentDistance(Actor* apActor, Actor* apTarget) {
    float base = fCombatChargingRelentDistancePadding_uValue_str;
    float width = Actor_GetWidth(apActor) + Actor_GetWidth(apTarget);
    return width * 1.4142135f + base;
}

// @f4 0x14123c740  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:315

struct Actor;

extern float fCombatChargingGoCloseIfNotHittingDistance_uValue_str;
float Actor_GetWidth(const Actor* actor);

float CombatAIFormulas::CalcGoCloseIfNotHittingDistance(Actor* first, Actor* second)
{
    const float separationMargin = fCombatChargingGoCloseIfNotHittingDistance_uValue_str;
    return (Actor_GetWidth(first) + Actor_GetWidth(second)) + separationMargin;
}


// @f4 0x14123c7a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_CloseMovement_lambda_93c9931c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_CloseMovement_lambda_93c9931c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_93c9931c_operator_call

// @f4 0x14123c820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_CloseMovement_lambda_cc0522a1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_CloseMovement_lambda_cc0522a1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_cc0522a1_operator_call

// @f4 0x14123c8b0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_CloseMovement_lambda_c151f267_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14123c8d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_CloseMovement_lambda_c151f267_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_CloseMovement_lambda_c151f267_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_c151f267_helper_func_cdecl

// @f4 0x14123c920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_CloseMovement_lambda_15b5d4af_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_CloseMovement_lambda_15b5d4af_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_15b5d4af_operator_call

// @f4 0x14123c970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_CloseMovement_lambda_15b5d4af_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_CloseMovement_lambda_15b5d4af_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_CloseMovement_lambda_15b5d4af_helper_func_cdecl

// @f4 0x142ac1900  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_CloseMovement {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_CloseMovement();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_CloseMovement()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_CloseMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_CloseMovement

// @f4 0x142ac1930  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_CloseMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement

// @f4 0x142ac1950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement

// @f4 0x142ac1960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement

// @f4 0x142ac1970  bscore/bscoremath.h:47
extern float DEG_1_CombatAIFormulas_CloseMovement;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_CloseMovement;

void init_DEG_15_CombatAIFormulas_CloseMovement()
{
	DEG_15_CombatAIFormulas_CloseMovement = real_41700000 * DEG_1_CombatAIFormulas_CloseMovement;
}

// @f4 0x142ac1990  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_CloseMovement {
extern float DEG_TO_RAD_CombatAIFormulas_CloseMovement;
extern float DEG_1_CombatAIFormulas_CloseMovement;

void init_DEG_1_CombatAIFormulas_CloseMovement()
{
    DEG_1_CombatAIFormulas_CloseMovement = DEG_TO_RAD_CombatAIFormulas_CloseMovement;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_CloseMovement

// @f4 0x142ac19b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_CloseMovement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_CloseMovement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_CloseMovement, 0);
}

// @f4 0x142ac19c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_CloseMovement {
extern float fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
extern float fBS2HkScaleSC_CombatAIFormulas_CloseMovement;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_CloseMovement()
{
    fBS2HkScaleSC_CombatAIFormulas_CloseMovement = 1.0f / fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_CloseMovement

// @f4 0x142ac19e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatAIFormulas_CloseMovement;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_CloseMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_CloseMovement()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_CloseMovement = DEG_15_CombatAIFormulas_CloseMovement;
}

// @f4 0x142ac1a00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_CloseMovement {
extern float DEG_1_CombatAIFormulas_CloseMovement;
extern float fSmallAngleS_CombatAIFormulas_CloseMovement;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_CloseMovement()
{
    fSmallAngleS_CombatAIFormulas_CloseMovement = DEG_1_CombatAIFormulas_CloseMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_CloseMovement

// @f4 0x142ac1a20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_CloseMovement {
extern float DEG_1_CombatAIFormulas_CloseMovement;
extern float fSmallAngleSpeedS_CombatAIFormulas_CloseMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_CloseMovement()
{
    fSmallAngleSpeedS_CombatAIFormulas_CloseMovement = DEG_1_CombatAIFormulas_CloseMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_CloseMovement

// @f4 0x142ac1a40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_CloseMovement {
extern float fBS2HkScaleSC_CombatAIFormulas_CloseMovement;
extern float vBS2HkScaleSC_CombatAIFormulas_CloseMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_CloseMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_CloseMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_CloseMovement()
{
	vBS2HkScaleSC_CombatAIFormulas_CloseMovement = fBS2HkScaleSC_CombatAIFormulas_CloseMovement;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_CloseMovement = fBS2HkScaleSC_CombatAIFormulas_CloseMovement;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_CloseMovement = fBS2HkScaleSC_CombatAIFormulas_CloseMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_CloseMovement

// @f4 0x142ac1a70  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
extern float vHk2BSScaleSC_CombatAIFormulas_CloseMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_CloseMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_CloseMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_CloseMovement()
{
	vHk2BSScaleSC_CombatAIFormulas_CloseMovement = fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_CloseMovement = fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_CloseMovement = fHk2BSScaleSC_CombatAIFormulas_CloseMovement;
}

// @f4 0x142bedfc0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bee020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_CloseMovement

// @f4 0x142bee030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_CloseMovement

// @f4 0x142bee040
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_CloseMovement()
{
}
