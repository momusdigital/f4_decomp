// Functions of game/magic/SummonCreatureEffect in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "NiObject.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTEventSink.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "AIProcess.h"
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "fields/SummonCreatureEffect.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BShkbAnimationGraph.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/MemoryManager.h"
#include "types/TESObjectCELL.h"
#include "types/BGSPrimitive.h"
#include "types/INSTANCE_FILTER.h"
#include "types/SummonPlacementEffect.h"
#include "enums/SOUND_LEVEL.h"

// @f4 0x140c85af0  game/magic/SummonCreatureEffect.cpp:720
namespace ns_SummonCreatureEffect_DoSummon {
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*);
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
class Actor;
class TESWorldSpace;
class TESForm;
class TESBoundObject;
class BGSDynamicPersistenceManager;
class EffectSetting;
class ActiveEffect;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct FormMethods {
    void* formMethods[46];
    bool (*IsBoundObject)(const TESForm*);
    void* referenceMethods[124];
    void (*MoveHavok)(TESObjectREFR*, bool);
};
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    FormMethods* Methods() const { return *reinterpret_cast<FormMethods* const*>(this); }
    TESFileArray* sourceFiles;
    unsigned flags, formID;
    unsigned short changeFlags;
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    unsigned char referenceData[136];
    TESObjectCELL* pParentCell;
    ObjectRefHandle* GetHandle(ObjectRefHandle* result);
};
class Actor : public TESObjectREFR {
public:
    unsigned char actorData[0x240];
    AIProcess* pCurrentProcess;
};
class EffectSetting {
public:
    unsigned char effectData[0x78];
    TESBoundObject* associatedItem;
};
class ActiveEffect {
public:
    unsigned char effectData[0x58];
    MagicTarget* target;
    unsigned char runtimeData[0x38];
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    BGSPrimitive* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    INSTANCE_FILTER* instanceFilter;
    BGSObjectInstanceExtra* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};

class TESDataHandler { public: ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&); };
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle* result, Actor*);
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class SummonCreatureEffect : public ActiveEffect {
public:
    NiPoint3 AppearLocation, AppearRotation;
    ActorHandle hSummonedCreature;
    SummonPlacementEffect* spSummonVisual;
    bool bPlacement, bSummonStarted, bSummonVisualPlaced;
    void DoSummon();
};
extern class Actor * MagicTarget_GetTargetAsActor(MagicTarget *self);
extern class EffectSetting * ActiveEffect_QEffectSetting(ActiveEffect const *self);
extern class TESWorldSpace * TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, class NiPoint3 const & arPoint);
extern bool Actor_ChangeProcessLevel_bool(Actor *self, bool & abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *self, class TESObjectREFR * apRef, class TESForm * apOwner);
extern int AiFormulas_GetSoundLevelValue(int aeSoundLevel, float afSoundLevelMult);
extern void AIProcess_SetActorsDetectionEvent(AIProcess *self, class Actor * __formal, class NiPoint3 const & arLocation, int aiSoundLevel, class TESObjectREFR * apRef);
extern void DeferredDeleter_Add_BSPointerHandle(void * ahRef);
extern void TESObjectREFR_SetDelete(TESObjectREFR *self, bool abDeleted);
// src: PC_PDB_2019 0x140c85af0
void SummonCreatureEffect::DoSummon() {
    if (!target) return;
    Actor* owner = MagicTarget_GetTargetAsActor(target);
    if (!owner || bSummonStarted) return;
    TESBoundObject* creature = ActiveEffect_QEffectSetting(this)->associatedItem;
    if (!creature || !creature->Methods()->IsBoundObject(creature)) return;
    TESObjectCELL* cell = owner->pParentCell;
    NiPointer<TESObjectREFR> spcreatureref;
    TESWorldSpace* world = TESObjectREFR_GetWorldSpace(owner);
    NEW_REFR_DATA refData;
    refData.location = AppearLocation;
    refData.direction = AppearRotation;
    refData.object = creature;
    refData.interior = cell;
    refData.world = world;
    refData.reference = 0;
    refData.addPrimitive = 0;
    refData.additionalData = 0;
    refData.extra.ptr = 0;
    refData.instanceFilter = 0;
    refData.modExtra = 0;
    refData.maxLevel = 0;
    refData.forcePersist = false;
    refData.clearStillLoadingFlag = true;
    refData.initializeScripts = true;
    refData.initiallyDisabled = false;
    ObjectRefHandle hcreatureRef = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
    RefManager::GetSmartPointer(hcreatureRef, spcreatureref);
    TESObjectREFR* ref = spcreatureref.ptr;
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            ActorHandle handle;
            if (!(actor->refCount & 0x3ff)) handle.value = BSUntypedPointerHandle_21_5_hNull;
            else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, actor);
            hSummonedCreature = handle;
            TESObjectREFR_SetLocationOnReference(actor, AppearLocation);
            actor->Methods()->MoveHavok(actor, false);
            bool bdeleteCreature;
            Actor_ChangeProcessLevel_bool(actor, bdeleteCreature, false, false);
            BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, actor, owner);
            if (AIProcess* process = owner->pCurrentProcess)
                AIProcess_SetActorsDetectionEvent(process, owner, AppearLocation, AiFormulas_GetSoundLevelValue(SOUND_LEVEL_LOUD, 1.0f), actor);
            if (bdeleteCreature) {
                ObjectRefHandle handle;
                DeferredDeleter_Add_BSPointerHandle(actor->GetHandle(&handle));
            } else {
                bPlacement = true;
                bSummonStarted = false;
            }
        } else {
            TESObjectREFR_SetDelete(ref, true);
        }
    }
}
}   // namespace ns_SummonCreatureEffect_DoSummon

// @f4 0x140c85dd0  game/magic/SummonCreatureEffect.cpp:635
namespace ns_SummonCreatureEffect_GetBestSummonLocation {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x, y, z;
};


class TESBoundObject : public TESForm
{
public:
    float GetBoundXYSize() const;
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        unsigned int iFlags;        // 0x00
        float fBaseCost;            // 0x04
        TESForm* pAssociatedForm;   // 0x08
    };

    char pad00[0x70];
    EffectSettingData data;         // 0x70
};

class Actor
{
public:
    virtual void ActorSlot0();
    virtual void ActorSlot1();
    virtual void ActorSlot2();
    virtual void ActorSlot3();
    virtual void ActorSlot4();
    virtual void ActorSlot5();
    virtual void ActorSlot6();
    virtual void ActorSlot7();
    virtual void ActorSlot8();
    virtual void ActorSlot9();
    virtual void ActorSlot10();
    virtual void ActorSlot11();
    virtual void ActorSlot12();
    virtual void ActorSlot13();
    virtual void ActorSlot14();
    virtual void ActorSlot15();
    virtual void ActorSlot16();
    virtual void ActorSlot17();
    virtual void ActorSlot18();
    virtual void ActorSlot19();
    virtual void ActorSlot20();
    virtual void ActorSlot21();
    virtual void ActorSlot22();
    virtual void ActorSlot23();
    virtual void ActorSlot24();
    virtual void ActorSlot25();
    virtual void ActorSlot26();
    virtual void ActorSlot27();
    virtual void ActorSlot28();
    virtual void ActorSlot29();
    virtual void ActorSlot30();
    virtual void ActorSlot31();
    virtual void ActorSlot32();
    virtual void ActorSlot33();
    virtual void ActorSlot34();
    virtual void ActorSlot35();
    virtual void ActorSlot36();
    virtual void ActorSlot37();
    virtual void ActorSlot38();
    virtual void ActorSlot39();
    virtual void ActorSlot40();
    virtual void ActorSlot41();
    virtual void ActorSlot42();
    virtual void ActorSlot43();
    virtual void ActorSlot44();
    virtual void ActorSlot45();
    virtual void ActorSlot46();
    virtual void ActorSlot47();
    virtual void ActorSlot48();
    virtual void ActorSlot49();
    virtual void ActorSlot50();
    virtual void ActorSlot51();
    virtual void ActorSlot52();
    virtual void ActorSlot53();
    virtual void ActorSlot54();
    virtual void ActorSlot55();
    virtual void ActorSlot56();
    virtual void ActorSlot57();
    virtual void ActorSlot58();
    virtual void ActorSlot59();
    virtual void ActorSlot60();
    virtual void ActorSlot61();
    virtual void ActorSlot62();
    virtual void ActorSlot63();
    virtual void ActorSlot64();
    virtual void ActorSlot65();
    virtual void ActorSlot66();
    virtual void ActorSlot67();
    virtual void ActorSlot68();
    virtual void ActorSlot69();
    virtual void ActorSlot70();
    virtual void ActorSlot71();
    virtual void ActorSlot72();
    virtual void ActorSlot73();
    virtual void ActorSlot74();
    virtual void ActorSlot75();
    virtual void ActorSlot76();
    virtual void ActorSlot77();
    virtual void ActorSlot78();
    virtual void ActorSlot79();
    virtual void ActorSlot80();
    virtual void ActorSlot81();
    virtual void ActorSlot82();
    virtual void ActorSlot83();
    virtual void ActorSlot84();
    virtual void ActorSlot85();
    virtual void ActorSlot86();
    virtual void ActorSlot87();
    virtual void ActorSlot88();
    virtual void ActorSlot89();
    virtual void ActorSlot90();
    virtual void ActorSlot91();
    virtual void ActorSlot92();
    virtual void ActorSlot93();
    virtual void ActorSlot94();
    virtual void ActorSlot95();
    virtual void ActorSlot96();
    virtual void ActorSlot97();
    virtual void ActorSlot98();
    virtual void ActorSlot99();
    virtual void ActorSlot100();
    virtual void ActorSlot101();
    virtual void ActorSlot102();
    virtual void ActorSlot103();
    virtual void ActorSlot104();
    virtual void ActorSlot105();
    virtual void ActorSlot106();
    virtual void ActorSlot107();
    virtual void ActorSlot108();
    virtual void ActorSlot109();
    virtual void ActorSlot110();
    virtual void ActorSlot111();
    virtual void ActorSlot112();
    virtual void ActorSlot113();
    virtual void ActorSlot114();
    virtual void ActorSlot115();
    virtual void ActorSlot116();
    virtual void ActorSlot117();
    virtual void ActorSlot118();
    virtual void ActorSlot119();
    virtual void ActorSlot120();
    virtual void ActorSlot121();
    virtual void ActorSlot122();
    virtual void ActorSlot123();
    virtual void ActorSlot124();
    virtual void ActorSlot125();
    virtual void ActorSlot126();
    virtual void ActorSlot127();
    virtual void ActorSlot128();
    virtual void ActorSlot129();
    virtual void ActorSlot130();
    virtual void ActorSlot131();
    virtual void ActorSlot132();
    virtual void ActorSlot133();
    virtual void ActorSlot134();
    virtual void ActorSlot135();
    virtual void ActorSlot136();
    virtual void ActorSlot137();
    virtual void ActorSlot138();
    virtual void ActorSlot139();
    virtual void ActorSlot140();
    virtual void ActorSlot141();
    virtual void ActorSlot142();
    virtual void ActorSlot143();
    virtual void ActorSlot144();
    virtual void ActorSlot145();
    virtual void ActorSlot146();
    virtual void ActorSlot147();
    virtual void ActorSlot148();
    virtual void ActorSlot149();
    virtual void ActorSlot150();
    virtual void ActorSlot151();
    virtual void ActorSlot152();
    virtual void ActorSlot153();
    virtual void ActorSlot154();
    virtual void ActorSlot155();
    virtual void ActorSlot156();
    virtual void ActorSlot157();
    virtual void ActorSlot158();
    virtual void ActorSlot159();
    virtual void ActorSlot160();
    virtual void ActorSlot161();
    virtual void ActorSlot162();
    virtual void ActorSlot163();
    virtual void ActorSlot164();
    virtual void ActorSlot165();
    virtual void ActorSlot166();
    virtual void ActorSlot167();
    virtual void ActorSlot168();
    virtual void ActorSlot169();
    virtual void ActorSlot170();
    virtual void ActorSlot171();
    virtual void ActorSlot172();
    virtual void ActorSlot173();
    virtual void ActorSlot174();
    virtual void ActorSlot175();
    virtual void ActorSlot176();
    virtual void ActorSlot177();
    virtual void ActorSlot178();
    virtual void ActorSlot179();
    virtual void ActorSlot180();
    virtual void ActorSlot181();
    virtual void ActorSlot182();
    virtual void ActorSlot183();
    virtual void ActorSlot184();
    virtual void ActorSlot185();
    virtual void ActorSlot186();
    virtual void ActorSlot187();
    virtual void ActorSlot188();
    virtual void ActorSlot189();
    virtual void ActorSlot190();
    virtual void ActorSlot191();
    virtual void ActorSlot192();
    virtual void ActorSlot193();
    virtual void ActorSlot194();
    virtual void ActorSlot195();
    virtual void ActorSlot196();
    virtual void ActorSlot197();
    virtual void ActorSlot198();
    virtual float GetFacingAngle() const;   // slot 199

    float GetRadius() const;
    unsigned char GetTraversalFlags() const;
};


class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;                      // 0x00
    char pad0c[0x30 - 0x0c];
};

struct BSPathingAvoidNode
{
    enum AVOID_NODE_TYPE { SPHERE = 0 };

    BSPathingAvoidNode(const NiPoint3& arCenter, float afRadius, float afCost)
        : Point1(arCenter), fRadius(afRadius), fCost(afCost), eType(SPHERE) {}
    BSPathingAvoidNode(const BSPathingAvoidNode& arNode)
    {
        Point1 = arNode.Point1;
        Point2 = arNode.Point2;
        fRadius = arNode.fRadius;
        fCost = arNode.fCost;
        eType = arNode.eType;
    }

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0c
    float fRadius;              // 0x18
    float fCost;                // 0x1c
    AVOID_NODE_TYPE eType;      // 0x20
};

// Stand-ins binding the out-of-line BSTArrayHeapAllocator / BSTArrayBase ctors and dtors.
struct BSTArrayHeapAllocatorCtor_BSTArrayHeapAllocator_ctor : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocatorCtor_BSTArrayHeapAllocator_ctor() throw();
};

struct BSTArrayHeapAllocator_dtor_ : BSTArrayHeapAllocatorCtor_BSTArrayHeapAllocator_ctor
{
    ~BSTArrayHeapAllocator_dtor_();
};

struct BSTArrayBaseCtor_BSTArrayBase_ctor : BSTArrayBase
{
    BSTArrayBaseCtor_BSTArrayBase_ctor() throw();
};

struct BSTArrayBase_dtor_ : BSTArrayBaseCtor_BSTArrayBase_ctor
{
    ~BSTArrayBase_dtor_();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray() { Clear(); }

    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem)
    {
        uint32_t uiCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        new (static_cast<T*>(data) + uiIndex) T(arItem);
    }
};

template <class T>
class BSTArrayRefCounted : public BSTArray<T>
{
public:
    BSTArrayRefCounted() : m_uiRefCount(0) {}
    ~BSTArrayRefCounted() { this->Clear(); }

    unsigned int m_uiRefCount;  // 0x18
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode>
{
};

class BSPathing
{
public:
    struct CheckLineOfSightFilter
    {
        virtual ~CheckLineOfSightFilter() {}
        virtual bool Filter(const void* apObject) const = 0;
    };

    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apEndLocation, CheckLineOfSightFilter* apFilter);
};

struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter
{
    CheckLineOfSightFilterMisc(bool abLargeObject) : bLargeObject(abLargeObject) {}
    virtual bool Filter(const void* apObject) const;

    bool bLargeObject;          // 0x08
};

class Pathing : public BSPathing
{
public:
    static Pathing* QInstance();

    BSPathingLocation MakePathingLocation(const Actor* apActor);
    bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arFoundLocation, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aeTraversalFlags, bool abCheckLOS) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
inline Pathing* Pathing::QInstance() { return BSTSingletonSDMBase_pinstanceS_Pathing; }

extern float fSummonedCreatureSearchRadius_uValue_str;         // summon search distance (512.0)
extern const float real_3f000000;   // 0.5f
extern const float fPathingLargeActorRadius_uValue_str;   // 80.0f

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

class SummonCreatureEffect : public ActiveEffect
{
public:
    bool GetBestSummonLocation(Actor* apOwnerActor, NiPoint3& arReturnLocation);
};

// src: PC_PDB_2019 0x140c85dd0
bool SummonCreatureEffect::GetBestSummonLocation(Actor* apOwnerActor, NiPoint3& arReturnLocation)
{
    bool bfound = false;
    TESForm* pform = QEffectSetting()->data.pAssociatedForm;
    if (pform && pform->IsBoundObject())
    {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(pform);
        BSPathingLocation ownerPathingLocation = Pathing::QInstance()->MakePathingLocation(apOwnerActor);
        float fownerRadius = apOwnerActor->GetRadius();
        float fsummonRadius = pobject->GetBoundXYSize();
        float fangle = apOwnerActor->GetFacingAngle();
        float fsin = sinf(fangle);
        float fcos = cosf(fangle);
        NiPoint3 searchLocation = NiPoint3(fsin, fcos, 0.0f) * (real_3f000000 * fSummonedCreatureSearchRadius_uValue_str + (fsummonRadius + fownerRadius)) + ownerPathingLocation.Location;

        BSPathingLocation searchPathingLocation;
        CheckLineOfSightFilterMisc filter(fsummonRadius > fPathingLargeActorRadius_uValue_str);
        Pathing::QInstance()->CheckLineOfSight(ownerPathingLocation, searchLocation, &searchPathingLocation, &filter);

        BSPathingAvoidNodeArray avoidNodeArray;
        avoidNodeArray.Add(BSPathingAvoidNode(ownerPathingLocation.Location, fsummonRadius + fownerRadius, 1000.0f));

        float fsearchRadius = fsummonRadius + fownerRadius + fSummonedCreatureSearchRadius_uValue_str;
        BSPathingLocation foundLocation;
        if (Pathing::QInstance()->FindClosestLocationForSphere(searchPathingLocation, fsearchRadius, fsummonRadius, foundLocation, &avoidNodeArray, apOwnerActor->GetTraversalFlags(), true))
        {
            arReturnLocation = foundLocation.Location;
            bfound = true;
        }
    }
    return bfound;
}
}   // namespace ns_SummonCreatureEffect_GetBestSummonLocation

// @f4 0x140c86370  game/magic/SummonCreatureEffect.cpp:779
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_SummonCreatureEffect_SaveGame {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140c86370 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types; untouched ranges are gaps named by their offset)


enum BSEventNotifyControl;
class BSTempEffect;
class NiLight;
enum TEMP_EFFECT_TYPE;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template, ObjectType, static GetSmartPointer with its parameters, both overloads);
// GetSmartPointer as the engine's header defines it, with the body of the game's own copy of this instance
// (0x140023740): the handle's entry gives the object, kept only while the entry is in use, of the handle's age,
// and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template, base over its interface, the constructors from a handle and from a const handle and
// their parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> > hHandle = ahHandle;
        TInterface::GetSmartPointer(hHandle, *this);
    }
};



// src: PDB 1.10.155 (base, the virtual destructor and slots, ExpandBuffer, SaveDataEndian, SaveFormID and their parameters, the
// SaveData overloads with their bodies as the game's own copies of them have them, members at their offsets, the size, 0x18)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ExpandBuffer(unsigned int auiMinSize);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
        {
            bool bValue = *apData;
            unsigned int uiNewPosition = iBufferPosition + auiSize;
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *(Buffer.pBuffer + iBufferPosition) = bValue;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
        }
    }

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};



// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 26, parameter names, static member, the size, 0x98; untouched
// ranges are gaps named by their offset)
class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget*);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3&);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual int Compare(ActiveEffect* apCompare);
    virtual void HandleEvent(const BSFixedString&);
    virtual void SwitchAttachedRoot(NiNode*, NiNode*);
    virtual void HandleQueuedStart();
    virtual bool ShouldDispelOnDeath() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual bool CanFinish() const;
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;

    static const unsigned int uiTypeID;

    unsigned char unknown00c[0x8c];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 39 (overload groups in descending slot order), static member, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57, parameter names, static members, the size, 0x30, gaps named by their offset)
class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer*);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool);
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect*) const;
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();

    static const NiRTTI ms_RTTI;
    static unsigned int uiNextID;

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 67, static members, the size, 0x48, gaps named by their offset)
class ReferenceEffect : public BSTempEffect
{
public:
    virtual ~ReferenceEffect();
    virtual bool Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject* apRoot);
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();
    virtual bool GetAttached() const;
    virtual void DetachImpl();

    static const NiRTTI ms_RTTI;
    static bool bUpdating;

    unsigned char unknown030[0x18];
};


// src: PDB 1.10.155 (bases, the destructor, the override declared, static member, the size, 0xa0, gaps named by their offset)
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~SummonPlacementEffect();
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>*);

    static const NiRTTI ms_RTTI;

    unsigned char unknown068[0x38];
};

// src: PDB 1.10.155 (base, the destructor, the overrides declared, members at their offsets, the size, 0xc8)
class SummonCreatureEffect : public ActiveEffect
{
public:
    virtual ~SummonCreatureEffect();
    virtual void Update(float);
    virtual void SetLocation(const NiPoint3&);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void HandleEvent(const BSFixedString&);
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QSummonedCreature() const;

    NiPoint3 AppearLocation;                                          // 98
    NiPoint3 AppearRotation;                                          // a4
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSummonedCreature;  // b0
    NiPointer<SummonPlacementEffect> spSummonVisual;                  // b8
    bool bPlacement;                                                  // c0
    bool bSummonStarted;                                              // c1
    bool bSummonVisualPlaced;                                         // c2
};

// src: PC_PDB_2019 0x140c86370
void SummonCreatureEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bPlacement, sizeof(bPlacement), 0);
    apSaveGameBuffer->SaveData(&bSummonStarted, sizeof(bSummonStarted), 0);
    apSaveGameBuffer->SaveData(&bSummonVisualPlaced, sizeof(bSummonVisualPlaced), 0);
    apSaveGameBuffer->SaveData(&AppearLocation, sizeof(AppearLocation), 0);
    apSaveGameBuffer->SaveData(&AppearRotation, sizeof(AppearRotation), 0);
    apSaveGameBuffer->SaveFormID(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(hSummonedCreature), 0);
    bool bvisualExists = spSummonVisual != 0;
    apSaveGameBuffer->SaveData(&bvisualExists, sizeof(bvisualExists), 0);
    if (spSummonVisual)
        spSummonVisual->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_SummonCreatureEffect_SaveGame
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140c865a0  game/magic/SummonCreatureEffect.cpp:801
namespace ns_SummonCreatureEffect_LoadGame {
typedef uint64_t vfunc_t(...);

class ActiveEffect;
class MemoryManager;
void SummonCreatureEffect_LoadGame(uint8_t *self,uint8_t *a1);
class ActiveEffect {
public:
    virtual void LoadGame(BGSLoadFormBuffer *);
};
class MemoryManager {
    friend void SummonCreatureEffect_LoadGame(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint8_t *, uint8_t *);

uint64_t SummonPlacementEffect_ctor_SummonCreatureEffect(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t DecRef(int64_t *p)
{
    uint32_t count = _InterlockedDecrement((long *)(p + 1));
    if (count == 0) (*(vfunc_t *)(*(vfunc_t **)(*p + 8)))(p);
    return count;
}

void SummonCreatureEffect_LoadGame(uint8_t *self,uint8_t *apLoadGameBuffer)
{
    int64_t *spSummonVisual_m_pObject2;
    uint8_t *this_00;
    int64_t *summonCreatureEffect;
    char home_8;

    MemoryContextScope ctx0(0x5c);
    ((ActiveEffect *)(self))->ActiveEffect::LoadGame((BGSLoadFormBuffer *)(apLoadGameBuffer));
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xc0), 1, 1);
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xc1), 1, 1);
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xc2), 1, 1);
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0x98), 0xc, 4);
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xa4), 0xc, 4);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5 (apLoadGameBuffer, (uint8_t *)(self + 0xb0));
    home_8 = '\0';
    ((BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)((uint8_t *)&home_8), 1, 1);
    if (home_8 != '\0') {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0xa0, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            summonCreatureEffect = (int64_t *)SummonPlacementEffect_ctor_SummonCreatureEffect(this_00);
        }
        else {
            summonCreatureEffect = (int64_t *)0x0;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*summonCreatureEffect + 0x188)))(summonCreatureEffect,apLoadGameBuffer);
        summonCreatureEffect[6] = (int64_t)(self + 0x10);
        spSummonVisual_m_pObject2 = *(int64_t * *)&((fields::SummonCreatureEffect *)self)->spSummonVisual_m_pObject;
        if (spSummonVisual_m_pObject2 != summonCreatureEffect) {
            _InterlockedIncrement((long *)&*(int *)(summonCreatureEffect + 1));
            *(int64_t * *)&((fields::SummonCreatureEffect *)self)->spSummonVisual_m_pObject = summonCreatureEffect;
            if (spSummonVisual_m_pObject2 != (int64_t *)0x0) {
                DecRef(spSummonVisual_m_pObject2);
            }
        }
        return;
    }
    return;
}
}   // namespace ns_SummonCreatureEffect_LoadGame
