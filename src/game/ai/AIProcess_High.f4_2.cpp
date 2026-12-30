// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <float.h>
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingStreamRead.h"
#include "Actor.h"
#include "types/BGSLoadedReferenceCollection.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BGSAttackData.h"
#include "types/ActorKnowledge.h"
#include "TESForm.h"
#include "types/ScrapHeap.h"
#include "shared/ProcessLists.h"
#include "types/HighProcessData.h"
#include "types/ObjectstoAcquire.h"
#include "types/BSNavmesh.h"
#include "types/BGSSoundOutput.h"

// @f4 0x140e3b8f0  game/ai/AIProcess_High.cpp:6975
namespace ns_AIProcess_CallforHelpQueued {


class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInterior() const;

    uint8_t referenceState[0xb8 - 0x30];
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t referencePadding;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {};

struct SmartPtr {
    SmartPtr() : object(nullptr) {}
    ~SmartPtr()
    {
        if (object)
            object->DecRefCount();
    }

    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    T* object;
};

template <unsigned IndexBits = 21, unsigned AgeBits = 5>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<> >
class BSPointerHandle : public Handle {};

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

class Crime {
public:
    uint8_t crimeState[8];
    BSPointerHandle<TESObjectREFR> item;
    BSPointerHandle<Actor> criminal;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

typedef bool (*EnumReferenceCallback)(TESObjectREFR*, int64_t);

class TESObjectCELL {
public:
    static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL* cell, const NiPoint3& center, float radius,
                                                       const NiPoint3& origin, float originRadius,
                                                       EnumReferenceCallback callback, int64_t data);
};


namespace AIProcessPriv {
bool FindDoorsToSendYellAlarm(TESObjectREFR* reference, int64_t data);
}


typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> AlarmDoors;

struct CallForHelpVisitor {
    CallForHelpVisitor(Actor* actor, Crime* offense, AlarmDoors* alarmDoors)
        : caller(actor), crime(offense), doors(alarmDoors)
    {
        const BSPointerHandle<Actor> criminalHandle = offense->criminal;
        BSPointerHandleManagerInterface<Actor>::GetSmartPointer(criminalHandle, criminal);
        alerted = false;
    }

    Actor* caller;
    Crime* crime;
    AlarmDoors* doors;
    NiPointer<Actor> criminal;
    bool alerted;
};

extern "C" BGSLoadedReferenceCollection* pLoadedReferenceCollection;
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" int iCrimeAlarmRecDistance_uValue_str;
extern "C" void ProcessLists_ForAllProcessArrays_FindActorsToRespondCrimeAlarmVisitor(ProcessLists* processes, CallForHelpVisitor& visitor);

class AIProcess {
public:
    void CallforHelpQueued(Actor* actor, Crime* crime);

private:
    uint8_t processState[0x10];
    HighProcessData* high;
};

// src: PC_PDB_2019 0x140e3b8f0
void AIProcess::CallforHelpQueued(Actor* apActor, Crime* apCrime)
{
    if (!high || !apCrime)
        return;

    const uint32_t itemHandle = apCrime->item.value;
    SmartPtr spcrimeRef;
    ResolveHandle(&itemHandle, spcrimeRef);
    AlarmDoors resultsA;
    const bool interior = apActor->GetInterior();
    const float radius = static_cast<float>(iCrimeAlarmRecDistance_uValue_str);
    if (interior) {
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(apActor->parentCell, apActor->position, radius,
                                                              apActor->position, radius, AIProcessPriv::FindDoorsToSendYellAlarm,
                                                              reinterpret_cast<int64_t>(&resultsA));
    } else {
        pLoadedReferenceCollection->EnumTeleportDoorsCloseToPoint(apActor->position, radius, apActor->position, radius,
                                                    AIProcessPriv::FindDoorsToSendYellAlarm,
                                                    reinterpret_cast<int64_t>(&resultsA));
    }
    CallForHelpVisitor AlarmVisitor(apActor, apCrime, &resultsA);
    ProcessLists_ForAllProcessArrays_FindActorsToRespondCrimeAlarmVisitor(BSTSingletonSDMBase_pinstanceS_ProcessLists, AlarmVisitor);
}
}   // namespace ns_AIProcess_CallforHelpQueued

// @f4 0x140e58310  game/ai/AIProcess_High.cpp:15179
namespace ns_AIProcess_ProcessAmbushWait_High {
class BSPathingLocation;
class TESObjectREFR;
class TESWorldSpace;
class PackageTarget;
class BSPathingAvoidNodeArray;
class Pathing;
struct KeySource;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsActorReference() const { return formType == 0x41; }

protected:
    struct ReferenceMethods {
        void* beforeIsDead[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const ReferenceMethods& GetReferenceMethods() const {
        return **reinterpret_cast<const ReferenceMethods* const*>(this);
    }

private:
    const TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    char remainingFormData[5];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    float GetDistanceSqFromPoint(const NiPoint3&) const;
    bool IsDead(bool excludeEssential) const { return GetReferenceMethods().isDead(this, excludeEssential); }

    char beforePosition[0xd0 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    NiPoint3 position;
    char afterPosition[0x110 - 0xdc];
};

enum DETECTION_PRIORITY { kAmbushDetectionPriority = 3 };

class Actor : public TESObjectREFR {
public:
    bool GetShouldAttackActor(Actor*, char);
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
    bool StartCombat(Actor*, Actor*);
    float GetHeight() const;
    float GetSneakHeight(bool) const;
    bool CanSneak() const;
    bool SetPathfindingGoal(class BSPathingLocation&, float, BSPathingAvoidNodeArray*);

    void SetAmbushing(bool ambushing) {
        if (ambushing)
            actionFlags |= kAmbushing;
        else
            actionFlags &= ~kAmbushing;
    }

private:
    enum { kAmbushing = 1u << 30 };
    char beforeActionFlags[0x130 - sizeof(TESObjectREFR)];
    unsigned int actionFlags;
};

class PlayerCharacter : public Actor {
public:
    bool BlocksSleepInterrupt() const { return (sleepFlags & (1 << 3)) != 0; }

private:
    char beforeSleepFlags[0xdfc - sizeof(Actor)];
    unsigned char sleepFlags;
};

// The handle manager retains the resolved object. This local ABI view leaves release to the caller.
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    T* get() const { return object; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Storage value;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class TESPackage {
public:
    const NiPoint3 GetSecondLocationCoord(Actor*);
    const NiPoint3 GetLocationCoord(Actor*);
    float GetPackageRadiusActorToLocation(Actor*, bool);
    void SetNeverRun(TESObjectREFR*, bool);
    TESWorldSpace* GetSecondLocationWorld(Actor*);
    bool IsTargetAtSecondLocation(Actor*, float);
    bool UsesCover() const { return (ambushFlags & 1) != 0; }

    char beforeAmbushFlags[0x2a];
    unsigned char ambushFlags;
    char beforeTarget[0x40 - 0x2b];
    PackageTarget* target;
};

void* Lookup_AndAssign(void*, void*, void*, KeySource*);

class BSPathingLocation {
public:
    BSPathingLocation(Pathing* pathing, NiPoint3& position, TESWorldSpace* world) {
        Lookup_AndAssign(pathing, this, &position, reinterpret_cast<KeySource*>(world));
    }
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);

    NiPoint3 position;
    const BSNavmeshInfo* navMesh;
    const BSTArrayBase* navMeshes;
    BSPathingCell* cell;
    unsigned short triangle;
    unsigned char locationType;
    unsigned char clientData;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void OnRead();
    virtual void OnUpdate();
    virtual bool UpdateRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    void SetStart(const BSPathingLocation& location) {
        const unsigned char oldClientData = start.clientData;
        start = location;
        start.clientData = oldClientData;
    }

    long refCount;
    unsigned int requestFlags;
    BSPathingLocation start;
    char beforeStandingHeight[0xc4 - 0x40];
    float standingHeight;
    char remainingRequestData[0x140 - 0xc8];
};

class PathingRequest : public BSPathingRequest {
public:
    virtual ~PathingRequest();
};

class PathingRequestCover : public PathingRequest {
public:
    PathingRequestCover();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);

    char beforeSearchRadius[0x14c - 0x140];
    float searchRadius;
    float sneakingHeight;
    float coverHeightTolerance;
    unsigned int maxCoverPoints;
    bool canSneak;
    char coverCriteria[3];
    unsigned short coverFlags;
    char beforeThreatPositions[2];
    NiPoint3 threatPosition;
    NiPoint3 threatDirection;
};

template <class T>
struct BSPathfindingTemporary : public T {
    BSPathfindingTemporary() { this->IncRef(); }
    virtual ~BSPathfindingTemporary() { this->DecRef(); }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* value) : object(value) {
        if (object)
            object->IncRef();
    }
    ~BSTSmartPointer() {
        T* const value = object;
        if (value && value->DecRef() == 0)
            delete value;
    }

private:
    T* object;
};

class PathingCoverLocation {
public:
    virtual ~PathingCoverLocation();
    BSPathingLocation location;
    char coverData[0x68 - 8 - sizeof(BSPathingLocation)];
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray() {
        T* item = GetData();
        if (item) {
            DestroyItems(item, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T* GetData() const { return static_cast<T*>(this->data); }

private:
    static void DestroyItems(T* first, unsigned int count) {
        if (count) {
            size_t remaining = count;
            do {
                first->~T();
                ++first;
            } while (--remaining);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class Pathing {
public:
    unsigned int GetCoverPoints(const BSTSmartPointer<PathingRequestCover>&, BSScrapArray<PathingCoverLocation>&);
};

struct HighProcessData {
    char beforeAcquireRetryDelay[0x3a4];
    float acquireRetryDelay;
    char beforeHasCoverGoal[0x585 - 0x3a8];
    bool hasCoverGoal;
};

class AIProcess {
public:
    bool SetTargetForPackage(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);

private:
    void ProcessAmbushWait_High(Actor*);
    void ProcessWander_High(Actor*, const NiPoint3*, float);

    char beforeHigh[0x10];
    HighProcessData* high;
    char beforeAcquireObject[0x88 - 0x18];
    ObjectstoAcquire* currentAcquireObject;
    char beforeTarget[0xbc - 0x90];
    BSPointerHandle<TESObjectREFR> target;
};

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
extern "C" bool Actor_IsPathingComplete(const Actor*); // IsPathingComplete.
extern "C" PlayerCharacter* pPlayer_2;
extern "C" Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern "C" float fAmbushOverRideRadiusforPlayerDetection_uValue_str; // Maximum distance for starting an ambush against the player.
extern "C" float appTimer_fDelta; // Frame duration.

static_assert(sizeof(TESForm) == 0x20, "form layout");
static_assert(sizeof(TESObjectREFR) == 0x110, "reference layout");
static_assert(sizeof(BSPathingLocation) == 0x30, "pathing location layout");
static_assert(sizeof(PathingCoverLocation) == 0x68, "cover location layout");
static_assert(sizeof(PathingRequestCover) == 0x180, "cover request layout");
static_assert(sizeof(BSScrapArray<PathingCoverLocation>) == 0x20, "scrap array layout");

// src: PC_PDB_2019 0x140e58310
void AIProcess::ProcessAmbushWait_High(Actor* apActor)
{
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    NiPoint3 pAmbushLoc = package->GetSecondLocationCoord(apActor);
    const float coverRadius = package->GetPackageRadiusActorToLocation(apActor, false);
    NiPointer<TESObjectREFR> sptarget;
    ObjectRefHandleManager::GetSmartPointer(target, sptarget);

    if (apActor->GetShouldAttackActor(pPlayer_2, -1) &&
        apActor->RequestDetectionLevel(pPlayer_2, kAmbushDetectionPriority) > 0) {
        const float alertRadius = fAmbushOverRideRadiusforPlayerDetection_uValue_str;
        if (!(pPlayer_2->GetDistanceSqFromReference(apActor, false, false, true) > alertRadius * alertRadius)) {
            apActor->StartCombat(pPlayer_2, nullptr);
            apActor->SetAmbushing(false);
            high->hasCoverGoal = false;
        }
    }

    TESObjectREFR* reference = sptarget.get();
    if (package->target) {
        if (reference && !reference->IsDisabled()) {
            if (reference->IsDeleted()) {
                package->SetNeverRun(reference, true);
                apActor->SetAmbushing(false);
                high->hasCoverGoal = false;
                AddToProcedureIndexRunning(apActor, 2);
                goto releaseTarget;
            }
            if (reference->IsDead(true) && !currentAcquireObject) {
                package->SetNeverRun(reference, true);
                apActor->SetAmbushing(false);
                high->hasCoverGoal = false;
                goto releaseTarget;
            }
        } else {
            if (!(high->acquireRetryDelay > 0.0f)) {
                SetTargetForPackage(apActor);
                if (!reference)
                    high->acquireRetryDelay = 10.0f;
            } else {
                high->acquireRetryDelay -= appTimer_fDelta;
            }
        }
    }

    {
        const float distance = apActor->GetDistanceSqFromPoint(package->GetLocationCoord(apActor));
        const float outerRadius = package->GetPackageRadiusActorToLocation(apActor, false) + 50.0f;
        if (distance > outerRadius * outerRadius) {
            apActor->SetAmbushing(false);
            high->hasCoverGoal = false;
            AddToProcedureIndexRunning(apActor, -1);
        } else if (package->UsesCover()) {
            if (!high->hasCoverGoal) {
                {
                    BSPathfindingTemporary<PathingRequestCover> coverRequest;
                    Pathing* pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
                    BSPathingLocation center(pathing, pAmbushLoc, package->GetSecondLocationWorld(apActor));
                    coverRequest.SetStart(center);
                    coverRequest.searchRadius = coverRadius;
                    coverRequest.coverHeightTolerance = 1024.0f;
                    coverRequest.maxCoverPoints = 200;
                    coverRequest.standingHeight = apActor->GetHeight();
                    coverRequest.sneakingHeight = apActor->GetSneakHeight(false);
                    coverRequest.canSneak = apActor->CanSneak();
                    BSScrapArray<PathingCoverLocation> coverLocationsArray;
                    const unsigned int found = BSTSingletonSDMBase_pinstanceS_Pathing->GetCoverPoints(
                        BSTSmartPointer<PathingRequestCover>(&coverRequest), coverLocationsArray);
                    if (found && coverLocationsArray.size) {
                        PathingCoverLocation* bestCover = coverLocationsArray.GetData();
                        BSPathingLocation* goal = bestCover ? &bestCover->location : nullptr;
                        apActor->SetPathfindingGoal(*goal, -1.0f, nullptr);
                        high->hasCoverGoal = true;
                    }
                }
                reference = sptarget.get();
            } else {
                apActor->SetAmbushing(true);
            }
        } else if (package->GetPackageRadiusActorToLocation(apActor, false) > 400.0f) {
            ProcessWander_High(apActor, &apActor->position, package->GetPackageRadiusActorToLocation(apActor, false));
        }
    }

    if (reference) {
        {
            const bool atSecondLocation = package->IsTargetAtSecondLocation(apActor, -1.0f);
            Actor* targetActor = nullptr;
            if (reference->IsActorReference())
                targetActor = static_cast<Actor*>(reference);
            if (atSecondLocation && targetActor &&
                (reference != pPlayer_2 || !pPlayer_2->BlocksSleepInterrupt())) {
                Actor_IsPathingComplete(apActor);
                if (!apActor->GetShouldAttackActor(targetActor, -1)) {
                    apActor->StartCombat(targetActor, nullptr);
                    high->hasCoverGoal = false;
                    apActor->SetAmbushing(false);
                }
            }
        }
    releaseTarget:
        reference->DecRefCount();
    }
}
}   // namespace ns_AIProcess_ProcessAmbushWait_High

// @f4 0x140e690c0  game/ai/AIProcess_High.cpp:822
namespace ns_HighProcessData_ctor {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern float CombatFormulas_GetRandomBetween(float afMin, float afMax);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self);

__forceinline void *GameAllocate(unsigned __int64 aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement((long *)&m_uiRefCount); }
    void DecRefCount() {
        unsigned uiNewRefCount = _InterlockedDecrement((long *)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
    void *operator new(size_t aSize) { return GameAllocate(aSize); }
    void operator delete(void *);
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : uiHandle(h.uiHandle) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle hHandle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle &h) : hHandle(h.hHandle) {}
    BSPointerHandle &operator=(const BSPointerHandle &h) {
        hHandle.uiHandle = h.hHandle.uiHandle;
        return *this;
    }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
template <class T, int N> class BSTSmallArray {
public:
    unsigned uiCapacityAndLocal;
    union {
        T *pHeap;
        char local[sizeof(T) * N < 8 ? 8 : sizeof(T) * N];
    };
    BSTArrayBase base;
    BSTSmallArray() : uiCapacityAndLocal(0x80000000) { BSTArrayBase_ctor(&base); }
};

struct BSTScatterTableSentinel;
extern const BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_BGSActionData;
template <class K, class V> struct BSTHashMap {
    unsigned __int64 pad00;
    unsigned pad08;
    unsigned uiSize, uiFree, uiLastFree;
    const void *pTerminator;
    unsigned __int64 allocatorPad;
    void *pTable;
    BSTHashMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_BGSActionData), pTable(0) {}
};

struct BSFixedString;
extern void BSFixedString_ctor(BSFixedString *self);
struct BSFixedString {
    const void *pData;
    BSFixedString() { BSFixedString_ctor(this); }
};
struct BSFixedStringCS;
extern void BSFixedStringCS_ctor(BSFixedStringCS *self);
struct BSFixedStringCS {
    const void *pData;
    BSFixedStringCS() { BSFixedStringCS_ctor(this); }
};
struct BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation *self);
struct BSPathingLocation {
    char data[0x30];
    BSPathingLocation() { BSPathingLocation_ctor(this); }
};
struct ActorMovementData;
extern void ActorMovementData_ctor(ActorMovementData *self);
struct ActorMovementData {
    char data[0x50];
    ActorMovementData() { ActorMovementData_ctor(this); }
};
struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock();
};
struct BSSpinLockMember : BSSpinLock {
    BSSpinLockMember() {
        owningThread = 0;
        lockCount = 0;
    }
};

class TESForm;
extern void TESForm_SetTemporary(TESForm *self);
class TESIdleForm {
public:
    char data[0x70];
    TESIdleForm();
    void SetTemporary() { TESForm_SetTemporary(reinterpret_cast<TESForm *>(this)); }
    void *operator new(size_t aSize) { return GameAllocate(aSize); }
    void operator delete(void *);
};

extern const void *StandardDetectionListener_vftable[];
class StandardDetectionListener : public NiRefObject {
public:
    StandardDetectionListener() { *reinterpret_cast<const void *const **>(this) = StandardDetectionListener_vftable; }
};

namespace NonMorphFaceManagement {
struct InstanceData {
    void *pChannels;
    InstanceData() : pChannels(0) {}
};
}
struct GunStateData {
    __int64 iState;
    float fTimers[3];
    GunStateData() : iState(-1) {
        fTimers[0] = -FLT_MAX;
        fTimers[1] = -FLT_MAX;
        fTimers[2] = -FLT_MAX;
    }
};
struct IDLE_REPLAY_DELAY {
    TESIdleForm* pIdle;
    float fTime;
};
struct BGSAnimationSequencer {
    unsigned uiCurrent;
    BSTHashMap<BSFixedString, void *> sequenceMap;
    BGSAnimationSequencer() : uiCurrent(0) {}
};
namespace MovementLargeDelta {
struct IdleSelectionData {
    unsigned __int64 a, b;
    IdleSelectionData() : a(0), b(0) {}
};
}
struct ReanimateData {
    ObjectRefHandle hCaster;
    void *pEffect;
    ReanimateData() : hCaster(BSUntypedPointerHandle_21_5_hNull), pEffect(0) {}
};
namespace Movement {
struct MaxSpeeds {
    float speeds[28];
    MaxSpeeds() {
        for (int i = 0; i < 28; ++i)
            speeds[i] = 0.0f;
    }
};
struct TypeData {
    BSFixedString typeName;
    MaxSpeeds defaultData;
    float fFloatHeight;
    float fFlightAngleGain;
    TypeData() : fFloatHeight(0.0f), fFlightAngleGain(0.1f) {}
};
}
template <class T> struct RHandleType {
    T *pEntry;
    RHandleType() : pEntry(0) {}
};
template <class T> struct BSTSmartPointer {
    T *_ptr;
    BSTSmartPointer() : _ptr(0) {}
};
struct AITimeStamp {
    float fTime;
    AITimeStamp() {}
    AITimeStamp(float afTime) : fTime(afTime) {}
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    void Start(float afNow, float afDuration) {
        fStartTime = afNow;
        fTargetTime = afDuration;
    }
};
struct BSSoundHandle {
    unsigned uiSoundID;
    bool bAssumeSuccess;
    unsigned char ucState;
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), ucState(0) {}
};

extern SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax;
extern SettingT<GameSettingCollection> fAIIdleWaitTime;
extern SettingT<GameSettingCollection> fAISocialTimerForConversationsMax;
extern SettingT<GameSettingCollection> fAISocialTimerForConversationsMin;
extern SettingT<GameSettingCollection> fAIStayonScriptHeadtrack;
extern SettingT<GameSettingCollection> fAItalktosameNPCtimer;
extern SettingT<INISettingCollection> fDeathForceCleared;
extern const unsigned EyeTrackingService_uiInvalidEyeHandleC;
extern unsigned uiStaticDetectionCounter;
extern float AITimer_fTimer;

class TESShout;
class IAIWorldLocation;
class NiNode;
class TESTopicInfo;
class TESPackage;
class DialogueItem;
class ActorValueInfo;
class NiBillboardNode;
class DetectionEvent;
class PathingRequest;
class Crime;
struct QueuedDialogueType;
struct AvoidAreaStruct;

struct HighProcessData {
    NonMorphFaceManagement::InstanceData NonMorphChannelsInstance;
    GunStateData GunState;
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> replayDelayA;
    int eVoiceState;
    TESShout *pCurrentShout;
    int eCurrentShoutVariation;
    float fVoiceTimeElapsed;
    float fVoiceRecoveryTime;
    float fHealthRegenDelay;
    float fConditionRegenDelay;
    float fStaminaRegenDelay;
    float fAPRegenDelay;
    float fRadsRegenDelay;
    const IAIWorldLocation *pSandBoxLocation;
    BSTArray<ActorHandle> LastSpokenToArray;
    BGSAnimationSequencer AnimSequencer;
    NiPoint3 PathingCurrentMovementSpeed;
    NiPoint3 PathingCurrentRotationSpeed;
    NiPoint3 PathingDesiredPosition;
    NiPoint3 PathingDesiredOrientation;
    NiPoint3 PathingDesiredMovementSpeed;
    NiPoint3 PathingDesiredRotationSpeed;
    MovementLargeDelta::IdleSelectionData PathingIdleSelectionEnums;
    ActorMovementData MovementOutput;
    float fMotionFeedbackTimer;
    float fLastBumpDirection;
    ObjectRefHandle hLastExtDoorActivated;
    float fActivationHeight;
    ReanimateData MyReanimateData;
    unsigned uiCRCA[3];
    Movement::TypeData CurrentMovementType;
    int eFadeState;
    float fFadeAlpha;
    TESObjectREFR *pTeleportFadeRef;
    float fElevatorFadeTimer;
    ObjectRefHandle HeadTrackingTargets[6];
    bool HeadTrackingTargetFlags[6];
    float fHeadTrackTargetTimer;
    NiPoint3 HeadTrackTargetOffset;
    float fHeadTrackHoldOffsetHoldTimer;
    float fHeadTrackTargetOffsetTimer;
    unsigned uiEyeTrackHandle;
    ObjectRefHandle hLastTarget;
    ObjectRefHandle hPathLookAtTarget;
    BSPathingLocation CachedPathingLocation;
    BSNavmesh *pCachedPathingLocationNavmesh;
    BSSpinLockMember CachedPathingLocationLock;
    float fPrevTailPitchChange;
    float fCachedActorHeight;
    AITimeStamp fBumpTimer;
    AITimeStamp fBumpReactionTimer;
    int eBumped;
    float fTakeBackTimer;
    AvoidAreaStruct *pAvoidAreas;
    float fAvoidWaitTimer;
    int ePlayerActionReactionType;
    BSFixedStringCS strVoiceSubtitle;
    BSTArray<void *> KnowledgeArray;
    BSReadWriteLock KnowledgeLock;
    BSTArray<QueuedDialogueType *> QueueofGreetingsArray;
    NiPointer<BGSAttackData> spAttackData;
    NiPoint3 LocationOffsetByWaterPoint;
    BGSSoundOutput *pOutputModel;
    unsigned uiActivateTopicID;
    float fDistanceSqFromPlayer;
    NiPoint3 DeathForceDirection;
    float fDeathForce;
    float fStaggerDirection;
    float fStaggerMagnitude;
    float fLastAngleToCamera;
    float fTalkTimer;
    float fDetectListTimer;
    float fIdleChatterTimer;
    float fClearTalkToListTimer;
    float fMaxAlpha;
    float fPackageEvalTimer;
    float fUseItemTimer;
    float fProcedureEvalTimer;
    float fCheckToTalkTimer;
    unsigned uiRandomEventID;
    NiNode *pNode;
    float fDelayTimer;
    float fDistanceMoved;
    float fTurnTime;
    float fEvaluateAcquireTimer;
    short iLastDetection;
    NiPoint3 LeftWeaponLastPos;
    NiPoint3 RightWeaponLastPos;
    ObjectRefHandle hGreetActor;
    float fSoundDelay;
    BSSoundHandle SoundHandle[2];
    float fGreetingTimer;
    float fExclusiveTimer;
    float fIdleTimer;
    float fDetectGreetTimer;
    float fBreathTimer;
    float fVoiceTimer;
    float fDyingTimer;
    float fAwarePlayerTimer;
    float fHelloTimer;
    TESTopicInfo *pLastGreeting;
    TESTopicInfo *pNextGreeting;
    TESIdleForm *pIdleToPlay;
    TESIdleForm *pTalkIdle;
    BSFixedString LoadingDynamicIdleFilename;
    ObjectRefHandle hIdleTarget;
    TESPackage *pCommandPackage;
    DialogueItem *pGreetTopic;
    ActorHandle hDialogTarget;
    RHandleType<NiNode> hFaceGenGeomHandle;
    float fScriptPackageEndTime;
    const ActorValueInfo *pLastCrippleValue;
    float fHealthBarAlphaValue;
    NiPointer<NiBillboardNode> spHealthBarNode;
    float fActorHealthPercentage;
    float fHealthBarEmittanceValue;
    int iNumberGuardsPursuing;
    float fReEquipArmorTimer;
    void *pLeveledSpellList;
    float fDetectionModifier;
    float fDetectionModifierTimer;
    float fLightLevel;
    float fSceneHeadTrackTimer;
    float fPCapVoiceFailsafeTimer;
    AITimeStamp fLightLevelTimeStamp;
    RHandleType<NiNode> hLipSynchAnim;
    float fLipTime;
    float fActivateDoorFailedTimer;
    unsigned iDetectionCounter;
    DetectionEvent *pActorsGeneratedDetectionEvent;
    NiPointer<StandardDetectionListener> spDetectionListener;
    AITimer UpdateDetectionTimer;
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmallArray<int, 2> QueuedActionA;
    BSTArray<void *> QueuedAdjustmentA;
    BSTArray<void *> LastQueuedAdjustmentA;
    NiPoint3 nipAnimationDelta;
    NiPoint3 AnimationAngleMod;
    float fAnimationUpdateDeltaTime;
    float fAbsorbVisualTimer;
    float fHitReactionTimer;
    float fHoldFaceTimer;
    float fTryTalkIdleTimer;
    unsigned short uiTryTalk;
    Crime *pCrimeToReactTo;
    char cLastTurnDir;
    char cLastTurn;
    unsigned char ucTracerCounter;
    int eCommandType;
    TESForm *pRetrieveTarget;
    ActorHandle hQueuedDialogueTarget;
    bool bProcessGreetSayTo;
    bool bCheckDeadTalk;
    bool bSkippedUpdate;
    bool bAutomaticFireAtLeastOne;
    bool bGreetingFlag;
    bool bPickNewIdle;
    bool bSkipVoiceEndIdleStop;
    bool bWeaponAlertDrawn;
    bool bDialoguewithPlayer;
    bool bInCommandState;
    bool bInWorkShopCommandState;
    bool bContinuingPackageforPC;
    bool bActivateAnim;
    bool bStop;
    bool bUnequippedArmorToSwim;
    bool bAllowForceReadyWeapon;
    bool bActivateReady;
    bool bDualCasting;
    bool bPlantedExplosive;
    bool bApproachingAutoTeleportDoor;
    bool bAllowDeathForce;
    bool bArrested;
    bool bForceGreeting;
    bool bQueuedActivation;
    bool bIsDoingSayTo;
    bool bHiding;
    bool bStopShoutAudioManually;
    bool bFarGeometry;
    bool bProcedureDoesEquip;
    bool bForceRotate;
    bool bSpeakingDeathLine;
    bool bFistsDrawn;
    bool bFreezeGraphLocomotionChannels;
    bool bFreezeGraphLocomotionEvents;
    bool bLastGraphAllowRotation;
    bool bLastGraphDriven;
    bool bActivateDoor;
    bool bStartedDialogue;
    bool bStartingAggroRadius;
    bool bPlayerActivated;
    bool bItemEquipQueued;
    bool bDoingCommand;
    bool bpCapLineFired;
    bool bUpdateMovmentTypeCacheQueued;
    bool bHasGreetingIdleChatterTicket;
    bool bProcessingForceEquip;
    bool bpCapLinePlaying;
    bool bFaceGenLoadPending;
    bool bDonotInterruptAnimation;
    bool bDialogueInterruptQueued;
    bool bpCapLineFailed;
    bool bPathingRequestQuickTurn;

    HighProcessData();
};

// src: PC_PDB_2019 0x140e690c0
HighProcessData::HighProcessData()
    : eVoiceState(0), pCurrentShout(0), eCurrentShoutVariation(-1), fVoiceTimeElapsed(0.0f), fVoiceRecoveryTime(0.0f),
      fHealthRegenDelay(0.0f), fConditionRegenDelay(0.0f), fStaminaRegenDelay(0.0f), fAPRegenDelay(0.0f), fRadsRegenDelay(0.0f),
      pSandBoxLocation(0), PathingCurrentMovementSpeed(NiPoint3_ZERO), PathingCurrentRotationSpeed(NiPoint3_ZERO),
      PathingDesiredPosition(NiPoint3_ZERO), PathingDesiredOrientation(NiPoint3_ZERO), PathingDesiredMovementSpeed(NiPoint3_ZERO),
      PathingDesiredRotationSpeed(NiPoint3_ZERO), fMotionFeedbackTimer(0.0f), fLastBumpDirection(0.0f),
      hLastExtDoorActivated(BSUntypedPointerHandle_21_5_hNull), fActivationHeight(0.0f), eFadeState(1), fFadeAlpha(0.0f), pTeleportFadeRef(0),
      fElevatorFadeTimer(0.0f), fHeadTrackTargetTimer(-1.0f), HeadTrackTargetOffset(NiPoint3_ZERO),
      fHeadTrackHoldOffsetHoldTimer(fAIHeadTrackStayInOffsetMax.uValue.f), fHeadTrackTargetOffsetTimer(0.0f), uiEyeTrackHandle(EyeTrackingService_uiInvalidEyeHandleC),
      hLastTarget(BSUntypedPointerHandle_21_5_hNull), hPathLookAtTarget(BSUntypedPointerHandle_21_5_hNull), pCachedPathingLocationNavmesh(0),
      CachedPathingLocationLock(), fPrevTailPitchChange(FLT_MAX), fCachedActorHeight(0.0f), fBumpTimer(0.0f),
      fBumpReactionTimer(-FLT_MAX), eBumped(-1), fTakeBackTimer(-1.0f), pAvoidAreas(0), fAvoidWaitTimer(0.0f),
      ePlayerActionReactionType(0),
      KnowledgeLock(),
      LocationOffsetByWaterPoint(NiPoint3_ZERO), pOutputModel(0),
      uiActivateTopicID(0), fDistanceSqFromPlayer(-1.0f), DeathForceDirection(NiPoint3_ZERO), fDeathForce(fDeathForceCleared.uValue.f),
      fStaggerDirection(0.0f), fStaggerMagnitude(0.0f), fLastAngleToCamera(0.0f), fTalkTimer(0.0f), fDetectListTimer(0.0f),
      fIdleChatterTimer(FLT_MAX), fClearTalkToListTimer(fAItalktosameNPCtimer.uValue.f), fMaxAlpha(1.0f), fPackageEvalTimer(0.0f),
      fUseItemTimer(0.0f), fProcedureEvalTimer(0.0f), uiRandomEventID(0xffffffff), pNode(0), fDelayTimer(0.0f), fDistanceMoved(0.0f),
      fTurnTime(0.0f), fEvaluateAcquireTimer(0.0f), iLastDetection(-1), LeftWeaponLastPos(NiPoint3_ZERO),
      RightWeaponLastPos(NiPoint3_ZERO), hGreetActor(BSUntypedPointerHandle_21_5_hNull), fSoundDelay(0.0f), fGreetingTimer(0.0f), fExclusiveTimer(0.0f),
      fIdleTimer(fAIIdleWaitTime.uValue.f), fDetectGreetTimer(0.0f), fBreathTimer(20.0f), fVoiceTimer(0.0f), fDyingTimer(0.0f),
      fAwarePlayerTimer(0.0f), pLastGreeting(0), pNextGreeting(0), pIdleToPlay(0), hIdleTarget(BSUntypedPointerHandle_21_5_hNull), pCommandPackage(0),
      pGreetTopic(0), hDialogTarget(reinterpret_cast<const ActorHandle &>(BSUntypedPointerHandle_21_5_hNull)),
      fScriptPackageEndTime(0.0f), pLastCrippleValue(0), fHealthBarAlphaValue(0.0f), fActorHealthPercentage(1.0f),
      fHealthBarEmittanceValue(0.0f), iNumberGuardsPursuing(0), fReEquipArmorTimer(0.0f), pLeveledSpellList(0),
      fDetectionModifier(0.0f), fDetectionModifierTimer(0.0f), fLightLevel(0.0f), fSceneHeadTrackTimer(fAIStayonScriptHeadtrack.uValue.f),
      fPCapVoiceFailsafeTimer(0.0f), fLightLevelTimeStamp(0.0f), fLipTime(0.0f), fActivateDoorFailedTimer(0.0f),
      iDetectionCounter(uiStaticDetectionCounter), pActorsGeneratedDetectionEvent(0), nipAnimationDelta(NiPoint3_ZERO),
      AnimationAngleMod(NiPoint3_ZERO), fAnimationUpdateDeltaTime(0.0f), fAbsorbVisualTimer(0.0f), fHitReactionTimer(-1.0f),
      fHoldFaceTimer(0.0f), fTryTalkIdleTimer(-1.0f), uiTryTalk(0), pCrimeToReactTo(0), cLastTurnDir(0), cLastTurn(0),
      ucTracerCounter(0), eCommandType(0), pRetrieveTarget(0), hQueuedDialogueTarget(reinterpret_cast<const ActorHandle &>(BSUntypedPointerHandle_21_5_hNull)),
      bProcessGreetSayTo(false), bCheckDeadTalk(false), bSkippedUpdate(false), bAutomaticFireAtLeastOne(false), bGreetingFlag(false),
      bPickNewIdle(true), bSkipVoiceEndIdleStop(false), bWeaponAlertDrawn(false), bDialoguewithPlayer(false), bInCommandState(false),
      bInWorkShopCommandState(false), bContinuingPackageforPC(false), bActivateAnim(false), bStop(false),
      bUnequippedArmorToSwim(false), bAllowForceReadyWeapon(true), bActivateReady(false), bDualCasting(false),
      bPlantedExplosive(false), bApproachingAutoTeleportDoor(false), bAllowDeathForce(true), bArrested(false), bForceGreeting(false),
      bQueuedActivation(false), bIsDoingSayTo(false), bHiding(false), bStopShoutAudioManually(false), bFarGeometry(false),
      bProcedureDoesEquip(false), bForceRotate(false), bSpeakingDeathLine(false), bFistsDrawn(false),
      bFreezeGraphLocomotionChannels(false), bFreezeGraphLocomotionEvents(false), bLastGraphAllowRotation(false),
      bLastGraphDriven(false), bActivateDoor(false), bStartedDialogue(false), bStartingAggroRadius(false), bPlayerActivated(false),
      bItemEquipQueued(false), bDoingCommand(false), bpCapLineFired(true), bUpdateMovmentTypeCacheQueued(false),
      bHasGreetingIdleChatterTicket(false), bProcessingForceEquip(false), bpCapLinePlaying(false), bFaceGenLoadPending(false),
      bDonotInterruptAnimation(false), bDialogueInterruptQueued(false), bpCapLineFailed(false), bPathingRequestQuickTurn(false) {
    for (int i = 0; i < 6; ++i) {
        HeadTrackingTargets[i] = ObjectRefHandle();
        HeadTrackingTargetFlags[i] = false;
    }
    if (++uiStaticDetectionCounter >= 12)
        uiStaticDetectionCounter = 0;
    fCheckToTalkTimer = CombatFormulas_GetRandomBetween(fAISocialTimerForConversationsMin.uValue.f, fAISocialTimerForConversationsMax.uValue.f);
    UpdateDetectionTimer.Start(AITimer_fTimer, 0.0f);
    spDetectionListener = new StandardDetectionListener;
    pTalkIdle = new TESIdleForm;
    pTalkIdle->SetTemporary();
    uiCRCA[0] = 0;
    uiCRCA[1] = 0;
    uiCRCA[2] = 0;
}
}   // namespace ns_HighProcessData_ctor
