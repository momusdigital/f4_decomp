// Functions of game/magic/GuideEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "shared/TESCondition.h"
#include "types/BGSKeyword.h"
#include "types/TeleportPath.h"
#include "types/TESConditionItem.h"
#include "types/ActorCause.h"
#include "enums/BSContainer.h"

// @f4 0x140c5da70  game/magic/GuideEffect.cpp:88
namespace ns_GuideEffect_lambda_536608b6_operator_call {
// src: TeleportPath::ComputeLength and TESQuestTarget::REF_DATA::GetTrackingRef
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template<class T, class Base> class BSPointerHandle {
public:
    unsigned id;
    BSPointerHandle() : id(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > TrackingHandle;
class TESQuestTarget {
public:
    struct REF_DATA { TrackingHandle GetTrackingRef() const; };
};
class TeleportPath : public TESQuestTarget::REF_DATA {
public:
    float ComputeLength();
};
struct PathChoice {
    void* origin;
    void* destination;
    TrackingHandle tracking;
    float length;
};
struct ShortestPathVisitor {
    PathChoice& best;
    void* const& origin;
    void* const& destination;
    unsigned GuideEffect_lambda_536608b6_operator_call(TeleportPath& path);
};
unsigned ShortestPathVisitor::GuideEffect_lambda_536608b6_operator_call(TeleportPath& apData) {
    float length = apData.ComputeLength();
    if (length < best.length) {
        best.origin = origin;
        best.destination = destination;
        best.tracking = apData.GetTrackingRef();
        best.length = length;
    }
    return BSContainer::Continue;
}
}   // namespace ns_GuideEffect_lambda_536608b6_operator_call

// @f4 0x140c5dfb0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_536608b6 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct REF_DATA;

struct Handle {
    uint32_t uiHandle;
};

struct FindNearestObjectiveFunctor {
    void* pField00;
    void* pField08;
    Handle kHandle;
    float fBestLength;
};

struct TargetFunctor {
    FindNearestObjectiveFunctor* pBest;
    void** ppField08;
    void** ppField10;
};

float TeleportPath_ComputeLength(REF_DATA* apRefData);
Handle* TESQuestTarget_REF_DATA_GetTrackingRef(const REF_DATA* apRefData, Handle* apOut);

struct RefDataArray {
    REF_DATA** pData;
    uint32_t uiAlloc;
    uint32_t uiPad0C;
    uint32_t uiSize;

    REF_DATA* const* begin() const { return !uiSize ? 0 : pData; }
    REF_DATA* const* end() const { return !uiSize ? 0 : pData + uiSize; }
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_536608b6(const RefDataArray* apArray, const TargetFunctor& functor)
{
    REF_DATA* const* pIt = apArray->begin();
    REF_DATA* const* pEnd = apArray->end();
    for (; pIt != pEnd; ++pIt) {
        REF_DATA* pRefData = *pIt;
        float fLength = TeleportPath_ComputeLength(pRefData);
        if (fLength < functor.pBest->fBestLength) {
            functor.pBest->pField00 = *functor.ppField08;
            functor.pBest->pField08 = *functor.ppField10;
            Handle kTemp;
            functor.pBest->kHandle = *TESQuestTarget_REF_DATA_GetTrackingRef(pRefData, &kTemp);
            functor.pBest->fBestLength = fLength;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_536608b6

// @f4 0x140c5e600  game/magic/GuideEffect.cpp:80
namespace ns_FindNearestObjectiveFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult { kContinue = 1 };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

private:
    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESQuest
{
public:
    bool GetActive() const;
};



// The field names below are inferred from construction, loading and use.
class TESQuestTarget
{
public:
    struct REF_DATA
    {
        BSPointerHandle<TESObjectREFR> GetTrackingRef() const;
        TeleportPath path;
    };

    uint8_t uiUnknown00; // meaning unknown
    TESCondition conditions;
    uint32_t aliasID;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*> references;
};

class QuestTargetArray : public BSTArray<TESQuestTarget*> {};

namespace
{
class FindNearestObjectiveFunctor
{
public:
    BSContainer::ForEachResult operator()(TESQuest* const& arQuest, QuestTargetArray* apTargetList);

    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR> trackingRef;
    float nearestLength;
};
}

// src: PC_PDB_2019 0x140c5e600
BSContainer::ForEachResult FindNearestObjectiveFunctor::operator()(TESQuest* const& arQuest, QuestTargetArray* apTargetList)
{
    if (arQuest->GetActive())
    {
        for (TESQuestTarget* target : *apTargetList)
        {
            for (TESQuestTarget::REF_DATA* ref : target->references)
            {
                float length = ref->path.ComputeLength();
                if (length < nearestLength)
                {
                    pQuest = arQuest;
                    pTarget = target;
                    trackingRef = ref->GetTrackingRef();
                    nearestLength = length;
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_FindNearestObjectiveFunctor_operator_call

// @f4 0x140c5e910  game/magic/GuideEffect.cpp:274
namespace ns_GuideEffect_CreateGuide {
class MemoryManager {
  public:
    void *Allocate(size_t, unsigned, bool) throw();
    void Deallocate(void *, bool) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
inline MemoryManager *GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
    NiPoint3A operator-(const NiPoint3A &other) const {
        NiPoint3A delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x)));
        return delta;
    }
};
extern const NiPoint3 NiPoint3_ZERO;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR {
  public:
    char referenceData[0xb8];
    TESObjectCELL *parentCell;
    char angles[0x10];
    NiPoint3 location;
};
class Actor : public TESObjectREFR {};
extern Actor *pPlayer_2;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *) throw();
class BSPathingRequest {
  public:
    virtual ~BSPathingRequest() throw();
    volatile long refCount;
    char pathParameters[0xd8 - 12];
    unsigned flags;
    char avoidance[0x140 - 0xdc];
    void *operator new(size_t n) throw() { return GetMemoryManager()->Allocate(n, 0, false); }
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};
class PathingRequest : public BSPathingRequest {
  public:
    PathingRequest() throw();
};
class BSPathingSolution {
  public:
    volatile long refCount;
    char pathNodes[0xa0 - 4];
    unsigned nodeCount;
    char state[12];
    BSPathingSolution() throw();
    ~BSPathingSolution() throw();
    void *operator new(size_t n) throw() { return GetMemoryManager()->Allocate(n, 0, false); }
    void operator delete(void *p) throw() { GetMemoryManager()->Deallocate(p, false); }
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const throw();
    bool FindTangentOnPath(float, NiPoint3 &) const throw();
};
template <class T> struct BSTSmartPointer {
    T *ptr;
    BSTSmartPointer(T *p) : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U> &p) : ptr(p.ptr) {
        if (ptr)
            ptr->IncRefCount();
    }
    ~BSTSmartPointer() throw() {
        T *old = ptr;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }
};
class BSPathing;
extern BSPathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern void Actor_BuildRequest_TESObjectCELL(Actor *, const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                          TESObjectCELL *, TESWorldSpace *, float, void *, bool) throw();
extern bool BSPathing_BuildPath(BSPathing *, const BSTSmartPointer<BSPathingRequest> &,
                          const BSTSmartPointer<BSPathingSolution> &) throw();
class BGSHazard;
class EffectSetting {
  public:
    char effectData[0x78];
    BGSHazard *pHazard;
};
class ActiveEffect {
  public:
    char effectState[0x98];
    EffectSetting *QEffectSetting() const throw();
};
struct SpawnData {
    BGSHazard *pHazard;
    TESObjectCELL *pCell;
    NiPoint3 Location, ImpactNormal, ForwardVector;
    ActorCause* pActorCause;
    float fDuration, fRadius, fMagnitude;
    bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(NiPoint3_ZERO), ForwardVector(NiPoint3_ZERO),
          pActorCause(0), fDuration(0), fRadius(0), fMagnitude(0), bMustSpawn(false),
          bPersistent(false), bIgnoreRadiusCheck(false) {}
};
struct Hazard {
    char data[0x28];
    long count;
};
extern Hazard *Hazard_Spawn(const SpawnData &) throw();
struct HazardHandle {
    unsigned value;
    HazardHandle(unsigned id) : value(id) {}
    HazardHandle(const HazardHandle &h) : value(h.value) {}
};
extern HazardHandle BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Hazard *) throw();
extern unsigned BSUntypedPointerHandle_21_5_hNull;
inline HazardHandle GetHandle(Hazard *spawned) {
    if (!(spawned->count & 0x3ff))
        return HazardHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(spawned);
}
extern unsigned BSTArray_Add_GuideEffect(void *, const HazardHandle &) throw();
extern unsigned iMagicGuideWaypoints_uValue_str;
extern float fMagicGuideSpacing_uValue_str;
class GuideEffect : public ActiveEffect {
    char closestTarget[0x18];
    struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    } hazardsA;
    bool CreateGuide(TESObjectREFR *);
};
// src: PC_PDB_2019 0x140c5e910
bool GuideEffect::CreateGuide(TESObjectREFR *apTarget) {
    bool success = false;
    BGSHazard *hazard = QEffectSetting()->pHazard;
    if (hazard && apTarget) {
        BSTSmartPointer<PathingRequest> request(new PathingRequest);
        {
            BSTSmartPointer<BSPathingRequest> argument(request);
            TESObjectCELL *cell = apTarget->parentCell;
            Actor *player = pPlayer_2;
            Actor_BuildRequest_TESObjectCELL(player, argument, apTarget->location, cell, TESObjectREFR_GetWorldSpace(apTarget),
                          -1.0f, 0, false);
        }
        unsigned &flags = request.get()->flags;
        flags &= ~8u;
        flags |= 4;
        BSTSmartPointer<BSPathingSolution> sppath(new BSPathingSolution);
        BSPathing_BuildPath(BSTSingletonSDMBase_pinstanceS_Pathing, BSTSmartPointer<BSPathingRequest>(request), sppath);
        if (sppath->nodeCount > 1) {
            NiPoint3 previous = NiPoint3_ZERO;
            float fparameter = 0.0f;
            for (unsigned i = 0; i < iMagicGuideWaypoints_uValue_str; ++i) {
                NiPoint3A location(NiPoint3_ZERO);
                sppath->FindPointOnPath(fparameter, fMagicGuideSpacing_uValue_str, true, fparameter, location,
                                        1.0f);
                NiPoint3 tangent(NiPoint3_ZERO);
                sppath->FindTangentOnPath(fparameter, tangent);
                if (i && (location - NiPoint3A(previous)).Length() < fMagicGuideSpacing_uValue_str)
                    continue;
                SpawnData spawnData;
                previous = location;
                spawnData.pHazard = hazard;
                spawnData.pCell = pPlayer_2->parentCell;
                spawnData.Location = location;
                spawnData.ForwardVector = tangent;
                spawnData.bMustSpawn = true;
                spawnData.bPersistent = true;
                spawnData.ImpactNormal = NiPoint3(0, 0, 1);
                Hazard *spawned = Hazard_Spawn(spawnData);
                if (spawned)
                    BSTArray_Add_GuideEffect(&hazardsA, GetHandle(spawned));
            }
            success = true;
        }
    }
    return success;
}
}   // namespace ns_GuideEffect_CreateGuide
