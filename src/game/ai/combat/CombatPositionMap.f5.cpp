// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"

// @f4 0x1408bfc40  game/ai/combat/CombatPositionMap.cpp:116
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPositionMap_CheckPosition_BSPointerHandle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;


template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(hNull.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return iBits != arHandle.iBits; }

    unsigned int iBits;
    static const BSUntypedPointerHandle<V0, V1> hNull;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }
};

template <class T0, class T1>
struct BSTTuple
{
    BSTTuple() : First(), Second() {}
    BSTTuple(const T0& arFirst, const T1& arSecond) : First(arFirst), Second(arSecond) {}

    BSTTuple& operator=(const BSTTuple& rhs)
    {
        if (&rhs != this)
        {
            First = rhs.First;
            Second = rhs.Second;
        }
        return *this;
    }

    T0 First;
    T1 Second;
};

class CombatPosition
{
public:
    CombatPosition() {}
    CombatPosition(const NiPoint3& arLocation, float afRadius) : Location(arLocation), fRadius(afRadius) {}

    const NiPoint3& QLocation() const { return Location; }
    float QRadius() const { return fRadius; }

    bool CheckOverlap(const CombatPosition& arPosition) const
    {
        NiPoint3 kDiff = Location - arPosition.Location;
        float fDistSq = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
        // Q14: reuse kDiff.z for the combined radius so the squared distance finishes in three scratch XMM registers without spilling xmm11
        kDiff.z = fRadius + arPosition.fRadius;
        return fDistSq < kDiff.z * kDiff.z;
    }

    NiPoint3 Location;
    float fRadius;
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry : protected BSTScatterTableDefaultKVStorage<TLookup, TStored>
{
    using BSTScatterTableDefaultKVStorage<TLookup, TStored>::Key;
    using BSTScatterTableDefaultKVStorage<TLookup, TStored>::Value;

    BSTScatterTableEntry* pNext;
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        // Q14: non-trivial empty destructor produces the conditional temporary flag in short-circuit && loop tests
        ~ConstIterator() {}

        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }

        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    static bool IsEmptySlot(EntryType* apCurr, const EntryType* apEnd) { return apCurr < apEnd && apCurr->pNext == 0; }

    ConstIterator begin() const
    {
        EntryType* pCurr = 0;
        EntryType* pEnd = 0;
        if (pTable)
        {
            pCurr = pTable;
            pEnd = pTable + this->uiSize;
            // Q14: helper predicate keeps the initial skip loop un-inverted
            while (IsEmptySlot(pCurr, pEnd))
            {
                ++pCurr;
            }
        }
        return ConstIterator(pCurr, pEnd);
    }

    ConstIterator end() const
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(pEnd, pEnd);
    }

    EntryType* pTable;
};

template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    using TTraits::TableType::begin;
    using TTraits::TableType::end;

    void GetNext(ConstIterator& aWhere, typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        if (aWhere.pCurr)
        {
            aKey = aWhere.pCurr->Key;
            aValue = aWhere.pCurr->Value;
        }
        ++aWhere;
    }
};

template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    enum POSITION
    {
        PRIMARY = 0,
        SECONDARY = 1,
        POSITION_COUNT = 2
    };

    class Key : public BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, POSITION>
    {
    public:
        Key() {}
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return First; }
        POSITION QPosition() const { return Second; }
    };

    bool CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afActorRadius, const NiPoint3& arLocation) const;

    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable> Map;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1408bfc40
bool CombatPositionMap::CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afActorRadius, const NiPoint3& arLocation) const
{
    bool bResult = true;
    CombatPosition checkPosition(arLocation, fCombatPositionRadiusBuffer.Float() + afActorRadius);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable>::ConstIterator iter = Map.begin();
    while (bResult && iter != Map.end())
    {
        Key positionKey;
        CombatPosition reservedPosition;
        Map.GetNext(iter, positionKey, reservedPosition);
        if (positionKey.QActor() != ahActor)
        {
            if (reservedPosition.CheckOverlap(checkPosition))
            {
                bResult = false;
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatPositionMap_CheckPosition_BSPointerHandle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408c0200  game/ai/combat/CombatPositionMap.cpp:202
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPositionMap_CheckAllyLOF {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
  NiPointer<Actor> owner;
  Actor *actor;
  explicit ResolvedActor(ActorHandle handle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, owner);
    actor = owner;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;
// GetRadius and IsInCombatWithActor both take the actor as their first argument.
extern float Actor_GetRadius(const Actor *self);
extern bool Actor_IsInCombatWithActor(const Actor *self, Actor *apActor);

struct CombatPosition {
  NiPoint3 Location;
  float fRadius;
  void Copy(const CombatPosition &arOther) {
    Location.x = arOther.Location.x;
    Location.y = arOther.Location.y;
    Location.z = arOther.Location.z;
    fRadius = arOther.fRadius;
  }
};
struct Key {
  ActorHandle hActor;
  unsigned int ePosition;
  Key() : hActor(BSUntypedPointerHandle_21_5_hNull), ePosition(0) {}
  Key &operator=(const Key &other) {
    if (&other != this)
      hActor = other.hActor;
    ePosition = other.ePosition;
    return *this;
  }
};
struct PositionEntry {
  Key key;
  CombatPosition value;
  PositionEntry *pNext;
};
struct PositionIterator {
  PositionEntry *pCurrent, *pLimit;
  PositionIterator(PositionEntry *apFirst, PositionEntry *apEnd) : pCurrent(apFirst), pLimit(apEnd) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return pCurrent < pLimit && !pCurrent->pNext; }
  void SkipEmpty() {
    while (IsEmpty())
      ++pCurrent;
  }
  void Get(Key &arKey, CombatPosition &arValue) const {
    if (pCurrent) {
      arKey = pCurrent->key;
      arValue.Copy(pCurrent->value);
    }
  }
  void Advance() {
    do {
      ++pCurrent;
    } while (pCurrent < pLimit && !pCurrent->pNext);
  }
  bool operator!=(const PositionIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned int uiCapacity;
  char allocationState[24];
  PositionEntry *pEntries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (pEntries) {
      it.pCurrent = pEntries;
      it.pLimit = pEntries + uiCapacity;
      it.SkipEmpty();
    }
    return PositionIterator(it.pCurrent, it.pLimit);
  }
  PositionIterator end() const {
    PositionEntry *pFinish = pEntries ? pEntries + uiCapacity : 0;
    return PositionIterator(pFinish, pFinish);
  }
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock);
  ~BSAutoReadLock();
};
inline BSAutoReadLock::BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) {
  arLock.LockForRead();
}
inline BSAutoReadLock::~BSAutoReadLock() {
  if (pLock)
    pLock->UnlockRead();
}

extern unsigned CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
class Capsule {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 origin, direction;
  float lengthSquared, radius;
  Capsule()
      : type(0), category(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType)), flags(0),
        lengthSquared(0), radius(0) {
    origin = NiPoint3::ZERO;
    direction = NiPoint3::ZERO;
  }
};
void CreateCapsule(Actor *, const NiPoint3 &, Capsule &, float);
} // namespace CombatMathUtilities
// CheckIntersection receives the two capsules by reference.
extern bool CombatMathUtilities_CheckIntersection_Capsule(const CombatMathUtilities::Capsule &,
                          const CombatMathUtilities::Capsule &);
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
  PositionTable Map;
  mutable BSReadWriteLock Lock;

protected:
  bool CreateLOF(Actor *, const NiPoint3 &,
                 CombatMathUtilities::Capsule &) const;

public:
  bool CheckAllyLOF(Actor *, const NiPoint3 &) const;
};

// src: PC_PDB_2019 0x1408c0200
bool CombatPositionMap::CheckAllyLOF(Actor *apActor,
                                     const NiPoint3 &arLocation) const {
  bool available = true;
  CombatPosition position;
  float actorRadius = Actor_GetRadius(apActor);
  position.Location = arLocation;
  position.fRadius = actorRadius + fCombatPositionRadiusBuffer.Float();
  CombatMathUtilities::Capsule actorCapsule, reservedActorLOF;
  CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
  BSAutoReadLock guard(Lock);
  PositionIterator it = Map.begin();
  while (available && it != Map.end()) {
    Key positionKey;
    CombatPosition reservedPosition;
    it.Get(positionKey, reservedPosition);
    it.Advance();
    ResolvedActor spreservedActor(positionKey.hActor);
    Actor *other = spreservedActor.actor;
    if (other && other != apActor && !Actor_IsInCombatWithActor(apActor, other)) {
      struct SphereOverlap {
        float distanceSquared;
        float combinedRadius;
      } overlap;
      float dx = reservedPosition.Location.x - position.Location.x;
      float dy = reservedPosition.Location.y - position.Location.y;
      float dz = reservedPosition.Location.z - position.Location.z;
      overlap.distanceSquared = dx * dx + dy * dy + dz * dz;
      overlap.combinedRadius = reservedPosition.fRadius + position.fRadius;
      if (overlap.distanceSquared < overlap.combinedRadius * overlap.combinedRadius)
        available = false;
      else if (CreateLOF(other, reservedPosition.Location,
                         reservedActorLOF) &&
               CombatMathUtilities_CheckIntersection_Capsule(reservedActorLOF, actorCapsule))
        available = false;
    }
  }
  return available;
}
}   // namespace ns_CombatPositionMap_CheckAllyLOF
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
