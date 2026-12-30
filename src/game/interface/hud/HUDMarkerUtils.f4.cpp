// Functions of game/interface/hud/HUDMarkerUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTSingletonImplicit.h"
#include "types/MapMarkerData.h"
#include "types/CombatGroup.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "NiAVObject.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140a3c050  game/interface/hud/HUDMarkerUtils.cpp:62
namespace ns_CalculateCompassMarkersFunctor_CalculateCompassAngle {

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};
// Reasoned name: saves and restores the thread's memory context (the same TLS value Setting.h sets to 99).
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

enum MarkerIconTypes : int;

// Member names inferred from the marker constructor and its consumers.
class HUDMarkerData
{
public:
    HUDMarkerData(TESObjectREFR&, MarkerIconTypes, bool, bool);

    BSPointerHandle<TESObjectREFR> hReference;
    float x, y, z;
    float screenX, screenY;
    float angle, distanceSquared, distance;
    MarkerIconTypes markerFrame;
    unsigned int elevationFrame, discoveryFrame, markerType;
    bool showFloatingQuestMarker, hostile;
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&&);
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class CalculateCompassMarkersFunctor
{
public:
    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR>, MarkerIconTypes, bool, bool);
};

extern TESObjectREFR* pPlayer_2;

// src: PC_PDB_2019 0x140a3c050
void CalculateCompassMarkersFunctor::CalculateCompassAngle(BSPointerHandle<TESObjectREFR> ahCompassRef,
    MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile)
{
    MemoryContextScope kContext(66);
    if (HUDMarkerDataA.Size < 48)
    {
        NiPointer<TESObjectREFR> sptargetRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahCompassRef, sptargetRef);
        if (sptargetRef && sptargetRef != pPlayer_2)
            HUDMarkerDataA.Add(HUDMarkerData(*sptargetRef, auiMarkerFrame, abShowFloatingQuestMarker, abHostile));
    }
}
}   // namespace ns_CalculateCompassMarkersFunctor_CalculateCompassAngle

// @f4 0x140a3c260  game/interface/hud/HUDMarkerUtils.cpp:136
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CalculateCompassMarkersFunctor_UpdateLocationMarkers {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESWorldSpace;
class PlayerCharacter : public TESObjectREFR
{
};
static inline bool TestFlag(const TESForm* form, unsigned bit)
{
    return (form->iFormFlags >> bit) & 1;
}
static inline float SquaredLength(const NiPoint3A& v)
{
    __m128 squares = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(squares);
}

// SIMD arithmetic uses four aligned lanes from each position.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object)
        {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry
{
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> class IndexArray : public BSTArray<T, BSTArrayHeapAllocator>
{
  public:
    bool empty() const { return this->size == 0; }
    T* entries() const { return static_cast<T*>(this->data); }
    struct IteratorBase
    {
        ~IteratorBase() {}
    };
    struct iterator : IteratorBase
    {
        T* value;
        iterator(T* p) : value(p) {}
        bool operator!=(const iterator& other) const { return value != other.value; }
    };
    iterator begin() const { return empty() ? 0 : entries(); }
    iterator end() const { return empty() ? 0 : entries() + this->size; }
    iterator erase(T* it)
    {
        unsigned index = static_cast<unsigned>(it - entries());
        unsigned remaining = this->size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        MoveItems(this->data, index, this->size - moved, moved, sizeof(T));
        --this->size;
        if (!this->size)
            return 0;
        return entries() + index;
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* Get(unsigned i) { return static_cast<T*>(this->data) + i; }
};
typedef BSScrapArray<RefHandle> WorldLocations;

struct HUDMarkerArena
{
    char pad[0x30];
    unsigned uiCount;
    unsigned pad34;
};

class CompassLocationComparator
{
  public:
    WorldLocations* worldLocations;
    NiPoint3 playerLocation;
};

extern PlayerCharacter* pPlayer_2;
extern float fSurvivalCompassLocationMaxDist_uValue_str;
extern float fHUDCompassLocationMaxDist_uValue_str;

extern void PlayerCharacter_GetMapMarkerArray(const PlayerCharacter* self, WorldLocations& arMarkers);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);
enum DifficultyLevel : int;
extern DifficultyLevel PlayerCharacter_GetDifficultyLevel(const PlayerCharacter* self);
extern MapMarkerData* TESObjectREFR_GetMapMarkerData(TESObjectREFR* self);
extern bool MapMarkerData_GetHidden(const MapMarkerData* self);
extern unsigned AddUnique_unsigned_int_BSTArrayHeapAllocator(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray, const unsigned& arValue);
extern unsigned ArrayPartitionRecursive_CompassLocationComparator(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray,
                              const CompassLocationComparator& arFunctor, unsigned aiLowIndex,
                              unsigned aiHighIndex);
extern void ArrayQuickSortRecursive_CompassLocationComparator(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray,
                          const CompassLocationComparator& arFunctor, unsigned aiLowIndex,
                          unsigned aiHighIndex);

enum MarkerIconTypes
{
    MARKER_ICON_LOCATION = 5
};
enum VisitAction
{
    Stop,
    Continue
};
struct LocationFilter
{
    WorldLocations& worldLocations;
    const NiPoint3& playerLocation;
    TESWorldSpace* const& pworldSpace;
    const float& locationMaxDistanceSq;
    const IndexArray<unsigned>::iterator& it;
    __forceinline VisitAction operator()(bool& remove) const
    {
        const unsigned idx = *it.value;
        bool sameWorld = false;
        float distSq = 0;
        if (idx < worldLocations.size)
        {
            NiPointer<TESObjectREFR> spmarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(idx), spmarker);
            if (spmarker.m_pObject)
            {
                AlignedPoint player(playerLocation);
                AlignedPoint diff;
                diff = _mm_sub_ps(spmarker.m_pObject->data.Location, _mm_load_ps(&player.x));
                distSq = SquaredLength(diff);
                sameWorld = pworldSpace == TESObjectREFR_GetWorldSpace(spmarker.m_pObject);
            }
        }
        remove = !sameWorld || distSq > locationMaxDistanceSq;
        return Continue;
    }
};
class CalculateCompassMarkersFunctor
{
  public:
    HUDMarkerArena HUDMarkerDataA;
    IndexArray<unsigned> CompassLocationIndices;
    unsigned uiLocationUpdateIndex;

    void UpdateLocationMarkers();
};

// The caller passes the local copy by address because the original handle has a copy constructor.
extern void CalculateCompassMarkersFunctor_CalculateCompassAngle(CalculateCompassMarkersFunctor* self, const RefHandle& ahCompassRef,
                          MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);

// src: PC_PDB_2019 0x140a3c260
void CalculateCompassMarkersFunctor::UpdateLocationMarkers()
{
    WorldLocations worldLocations;
    PlayerCharacter_GetMapMarkerArray(pPlayer_2, worldLocations);
    const NiPoint3 playerLocation = pPlayer_2->data.Location;
    TESWorldSpace* const pworldSpace = TESObjectREFR_GetWorldSpace(pPlayer_2);
    const float maxDistance = PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6 ? fSurvivalCompassLocationMaxDist_uValue_str : fHUDCompassLocationMaxDist_uValue_str;
    const float locationMaxDistanceSq = maxDistance * maxDistance;

    IndexArray<unsigned>& indices = CompassLocationIndices;
    IndexArray<unsigned>::iterator it = indices.begin();
    LocationFilter visit = {worldLocations, playerLocation, pworldSpace, locationMaxDistanceSq, it};
    VisitAction action = Continue;
    while (it != indices.end() && action == Continue)
    {
        bool remove;
        action = visit(remove);
        if (remove)
            it = indices.erase(it.value);
        else
            ++it.value;
    }

    if (worldLocations.size)
    {
        for (size_t n = 10; n; --n)
        {
            uiLocationUpdateIndex = uiLocationUpdateIndex % worldLocations.size;
            NiPointer<TESObjectREFR> spmarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(uiLocationUpdateIndex), spmarker);
            if (spmarker.m_pObject)
            {
                MapMarkerData* marker = TESObjectREFR_GetMapMarkerData(spmarker.m_pObject);
                if (!TestFlag(spmarker.m_pObject, 11) && marker && !MapMarkerData_GetHidden(marker) &&
                    pworldSpace == TESObjectREFR_GetWorldSpace(spmarker.m_pObject))
                {
                    AlignedPoint player(playerLocation);
                    AlignedPoint diff;
                    diff = _mm_sub_ps(spmarker.m_pObject->data.Location, _mm_load_ps(&player.x));
                    if (!(SquaredLength(diff) > locationMaxDistanceSq))
                        AddUnique_unsigned_int_BSTArrayHeapAllocator(indices, uiLocationUpdateIndex);
                }
            }
            ++uiLocationUpdateIndex;
        }
    }

    CompassLocationComparator comparator = {&worldLocations, playerLocation};

    if (indices.size > 1)
    {
        // Recursive sorting checks its upper bound again after excluding empty and single-element arrays.
        const unsigned last = indices.size - 1;
        if (last)
        {
            const unsigned pivot = ArrayPartitionRecursive_CompassLocationComparator(indices, comparator, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_CompassLocationComparator(indices, comparator, 0, pivot - 1);
            if (pivot < indices.size - 1)
                ArrayQuickSortRecursive_CompassLocationComparator(indices, comparator, pivot + 1, last);
        }
    }

    for (unsigned i = 0; i < CompassLocationIndices.size && i < 15 && HUDMarkerDataA.uiCount < 48; ++i)
    {
        const unsigned idx = CompassLocationIndices.entries()[i];
        NiPointer<TESObjectREFR> spmarker;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(idx), spmarker);
        if (spmarker.m_pObject && !TestFlag(spmarker.m_pObject, 11) && TESObjectREFR_GetMapMarkerData(spmarker.m_pObject))
        {
            RefHandle h = *worldLocations.Get(CompassLocationIndices.entries()[i]);
            CalculateCompassMarkersFunctor_CalculateCompassAngle(this, h, MARKER_ICON_LOCATION, false, false);
        }
    }
}
}   // namespace ns_CalculateCompassMarkersFunctor_UpdateLocationMarkers
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140a3c750  game/interface/hud/HUDMarkerUtils.cpp:225
namespace ns_CalculateCompassMarkersFunctor_UpdateEnemyMarkers {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

class PlayerCharacter : public Actor {
public:
  template <class F> __forceinline void ForEachActorToDisplayOnTheHUD(F aFunctor) {
    BSAutoLock<BSSpinLock> lock(actorToDisplayOnHUDLock);
    for (ActorHandle hActor : actorsToDisplayOnTheHUD)
      aFunctor(hActor);
  }
  char playerData[0x628 - 0x30];
  BSSpinLock actorToDisplayOnHUDLock;
  char playerData2[0xc68 - 0x630];
  ObjectRefHandle homingTarget;
  float homingTargetTimer;
  NiAVObject* targeted3D;
  CombatGroup* combatGroup;
  BSTArray<ActorHandle> actorsToDisplayOnTheHUD;
};

extern PlayerCharacter *pPlayer_2;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern void PlayerCharacter_FindActorsToDisplayOnTheHUD(PlayerCharacter *self);
extern bool ActorUtils_IsReconScopeTarget(const Actor &arActor);

enum MarkerIconTypes {
  MARKER_ICON_ENEMY = 4,
  MARKER_ICON_HOMING = 6,
  MARKER_ICON_RECON = 10
};
class CalculateCompassMarkersFunctor {
public:
  char HUDMarkerDataA[0x38];
  BSTArray<unsigned int> CompassLocationIndices;
  unsigned int uiLocationUpdateIndex;
  void CalculateCompassAngle(ObjectRefHandle ahCompassRef,
                             MarkerIconTypes auiMarkerFrame,
                             bool abShowFloatingQuestMarker, bool abHostile);
  void UpdateEnemyMarkers();
};

// src: PC_PDB_2019 0x140a3c750
void CalculateCompassMarkersFunctor::UpdateEnemyMarkers() {
  PlayerCharacter_FindActorsToDisplayOnTheHUD(pPlayer_2);
  pPlayer_2->ForEachActorToDisplayOnTheHUD([this](ActorHandle hActor) {
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hActor, spActor);
    if (spActor.m_pObject) {
      bool bRecon = ActorUtils_IsReconScopeTarget(*spActor.m_pObject);
      CalculateCompassAngle(hActor,
                            bRecon ? MARKER_ICON_RECON : MARKER_ICON_ENEMY,
                            bRecon, true);
    }
  });
  ObjectRefHandle hHoming = pPlayer_2->homingTarget;
  if (hHoming.iBits != BSUntypedPointerHandle_21_5_hNull.iBits)
    CalculateCompassAngle(hHoming, MARKER_ICON_HOMING, true, true);
}
}   // namespace ns_CalculateCompassMarkersFunctor_UpdateEnemyMarkers

// @f4 0x140a3ca50  game/interface/hud/HUDMarkerUtils.cpp:89
namespace ns_HUDMarkerUtils_lambda_a1f1457e_operator_call {


// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESFileArray;

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    class Event;
}



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (ACTOR_LIFE_STATE)
// src: modding-community layout (the values; only the ones named here are used)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3
};


// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (move mode in bits 0 to 13, fly state in 14 to 16, life state in 17 to 20)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (the life state bits read as the enumeration)
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)uiLifeState; }

    uint32_t uiMoveMode : 14;               // 08
    uint32_t uiFlyState : 3;
    uint32_t uiLifeState : 4;
    uint32_t uiKnockState : 4;
    uint32_t uiMeleeAttackState : 3;
    uint32_t uiMoreStateBits : 4;
    uint32_t uiStateFlags2;                 // 0c
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsInCombatWithActor(Actor* apOther) const;   // src: PC_PDB_2019 0x140dff960
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSDefaultObjectManager)
// src: reasoned name (the table of default objects, indexed by their number; the keyword that marks a quest target
// as an enemy is number 17e, at bf0)
class BGSDefaultObjectManager
{
public:
    enum
    {
        kQuestTargetEnemyKeyword = 0x17e
    };

    TESForm* objectArray[0x180];            // 00
};


// src: PC_PDB_2019 (TESQuestTarget)
class TESQuestTarget
{
public:
    // src: PC_PDB_2019 (TESQuestTarget::REF_DATA)
    // src: reasoned name (the members: two counts of target entries and a flag that hides the compass marker)
    class REF_DATA
    {
    public:
        BSPointerHandle<TESObjectREFR> GetReference(bool abActive) const;   // src: PC_PDB_2019 0x1405faf50
        BSPointerHandle<TESObjectREFR> GetTrackingRef() const;              // src: PC_PDB_2019 0x1405fb040

        uint64_t unk00;                     // 00
        uint64_t unk08;                     // 08
        uint32_t uiTrackingCount;           // 10
        uint32_t unk14;                     // 14
        uint64_t unk18;                     // 18
        uint64_t unk20;                     // 20
        uint32_t uiReferenceCount;          // 28
        uint32_t unk2c;                     // 2c
        uint64_t unk30;                     // 30
        uint64_t unk38;                     // 38
        uint64_t unk40;                     // 40
        bool bHidden;                       // 48
    };
};

// src: PC_PDB_2019 (MarkerIconTypes)
// src: reasoned name (the values used here)
enum MarkerIconTypes
{
    MARKER_ICON_QUEST = 1,
    MARKER_ICON_QUEST_DOOR = 2,
    MARKER_ICON_QUEST_ENEMY = 5
};

// src: PC_PDB_2019 (CalculateCompassMarkersFunctor)
class CalculateCompassMarkersFunctor
{
public:
    // src: PC_PDB_2019 0x140a3c050
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR> ahRef, MarkerIconTypes aeType, bool abQuest,
        bool abHostile);
};

// src: PC_PDB_2019 0x140154ea0 (TESObjectREFR::GetAsActor)
Actor* GetAsActor_TESForm(TESObjectREFR* apRef);
// The player.
extern Actor* pPlayer_2;

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/Interface/HUD/HUDMarkerUtils.cpp; it captures the hostile
// flag by reference and the functor)
struct lambda_a1f1457ea9b2191ce6ebf992608a68a1
{
    BSContainer::ForEachResult operator()(const TESQuestTarget::REF_DATA* apData) const;

    bool& rbHostile;
    CalculateCompassMarkersFunctor* pThis;
};

// src: PC_PDB_2019 0x140a3ca50
// Picks the compass icon of one quest target and adds its marker.
BSContainer::ForEachResult lambda_a1f1457ea9b2191ce6ebf992608a68a1::operator()(
    const TESQuestTarget::REF_DATA* apData) const
{
    MarkerIconTypes eType = MARKER_ICON_QUEST;
    if (apData->uiReferenceCount != 0) {
        // A target with references of its own is shown as a door marker.
        eType = MARKER_ICON_QUEST_DOOR;
    } else {
        // Look the target reference up.
        // Q14: the lookup goes through an inline helper whose pointer is copied into the owning holder; a single
        // holder handed straight to the lookup zeroes the pointer before the handle call and compiles differently.
        BSScopedHandleRef<TESObjectREFR> sptargetRef(LookupRefByHandle(apData->GetReference(true)));
        if (sptargetRef) {
            // A target that carries the enemy keyword gets the enemy icon.
            // Q14: the keyword list is reached through a base class pointer taken before the default objects are
            // fetched; calling HasKeyword on the reference directly swaps two saved registers in the whole function.
            IKeywordFormBase* pKeywordForm = sptargetRef;
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pEnemyKeyword =
                (BGSKeyword*)rManager.objectArray[BGSDefaultObjectManager::kQuestTargetEnemyKeyword];
            if (pKeywordForm->HasKeyword(pEnemyKeyword, 0))
                eType = MARKER_ICON_QUEST_ENEMY;
            // Until a hostile target is found, a living, conscious actor in combat with the player is one.
            if (!rbHostile) {
                Actor* pActor = GetAsActor_TESForm(sptargetRef);
                if (pActor)
                    rbHostile = !pActor->IsDead(false) && pActor->GetLifeState() != ACTOR_LIFE_STATE_UNCONSCIOUS
                        && pActor->IsInCombatWithActor(pPlayer_2);
            }
        }
    }
    // A visible target with something to point at gets its compass marker.
    if (!apData->bHidden && (apData->uiReferenceCount != 0 || apData->uiTrackingCount != 0))
        pThis->CalculateCompassAngle(apData->GetTrackingRef(), eType, true, rbHostile);
    // Go on with the next target.
    return BSContainer::kContinue;
}
}   // namespace ns_HUDMarkerUtils_lambda_a1f1457e_operator_call

// @f4 0x140a3cbd0  game/interface/hud/HUDMarkerUtils.cpp:150
namespace ns_HUDMarkerUtils_lambda_e16ddf27_operator_call {
class TESWorldSpace;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;   // src: PC_PDB_2019 0x14040f290

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the list of HUD marker references the callback walks: the handles at 08, their count at 18)
class HUDMarkerRefList
{
public:
    void* unk00;                                    // 00
    BSPointerHandle<TESObjectREFR>* pHandles;       // 08
    uint32_t uiCapacity;                            // 10
    uint32_t uiPad14;                               // 14
    uint32_t uiSize;                                // 18
};

// src: reasoned name (four floats in one SSE register, readable one by one)
union HUDMarkerVector
{
    __m128 v;
    float f[4];
};

// src: PC_PDB_2019 (the closure of a lambda in Game/Interface/HUD/HUDMarkerUtils.cpp: four captures by reference)
// src: reasoned name (the captures: the marker list, the centre point, the current worldspace, the largest squared
// distance kept)
struct lambda_e16ddf2766488de3515c3a6b5dab2970
{
    HUDMarkerRefList& kMarkers;
    const NiPoint3& kCenter;
    TESWorldSpace*& pWorldSpace;
    const float& fMaxDistanceSquared;

    BSContainer::ForEachResult operator()(const uint32_t& iter, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140a3cbd0
BSContainer::ForEachResult lambda_e16ddf2766488de3515c3a6b5dab2970::operator()(const uint32_t& iter,
    bool& abRemove) const
{
    HUDMarkerRefList& markers = kMarkers;
    uint32_t uiIndex = iter;
    // A marker past the end of the list is removed.
    // Q14: every removal leaves through the one shared exit below; writing each as its own early return gives every
    // path its own copy of the store and the epilogue.
    if (uiIndex >= markers.uiSize)
        goto remove;
    {
        float fDistanceSquared;
        bool bSameWorld;
        {
            // Look the marker reference up; a marker whose reference is gone is removed. The reference is
            // dropped at the end of this block.
            // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here
            // keeps the pointer in its stack slot and reads it back after every call.
            BSScopedHandleRef<TESObjectREFR> spmarker(LookupRefByHandle(markers.pHandles[uiIndex]));
            if (!spmarker)
                goto remove;
            // Squared distance from the centre point to the marker reference.
            const NiPoint3& center = kCenter;
            HUDMarkerVector centerPoint;
            centerPoint.f[0] = center.x;
            centerPoint.f[1] = center.y;
            centerPoint.f[2] = center.z;
            HUDMarkerVector offset;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&spmarker->location.x), centerPoint.v);
            _mm_store_ps(offset.f, delta);
            __m128 sum = _mm_mul_ps(delta, delta);
            __m128 part = _mm_shuffle_ps(sum, sum, 0x99);
            sum = _mm_add_ss(sum, part);
            part = _mm_shuffle_ps(part, part, 0x55);
            sum = _mm_add_ss(sum, part);
            fDistanceSquared = _mm_cvtss_f32(sum);
            // Whether the marker reference is in the current worldspace.
            bSameWorld = pWorldSpace == spmarker->GetWorldSpace();
        }
        // A marker in another worldspace or too far away is removed.
        if (!bSameWorld || fDistanceSquared > fMaxDistanceSquared)
            goto remove;
    }
    // The marker is kept.
    abRemove = false;
    return BSContainer::kContinue;
remove:
    abRemove = true;
    return BSContainer::kContinue;
}
}   // namespace ns_HUDMarkerUtils_lambda_e16ddf27_operator_call
