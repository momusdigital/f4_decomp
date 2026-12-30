// Functions of game/ai/movement/MovementAvoidanceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTSingletonSDM.h"
#include "types/ScrapHeap.h"

// @f4 0x140f24f60  game/ai/movement/MovementAvoidanceManager.cpp:158
namespace ns_MovementAvoidanceManager_GetNClosestActorsWithinRangeOfPoint {

// src: PC_PDB_2019 0x140f24f60

class MovementAvoidancePriority {
public:
    MovementAvoidancePriority() {}
    MovementAvoidancePriority(const MovementAvoidancePriority& other)
        : iPriority(other.iPriority), iTieBreaker(other.iTieBreaker) {}

    MovementAvoidancePriority& operator=(const MovementAvoidancePriority& other)
    {
        iPriority = other.iPriority;
        iTieBreaker = other.iTieBreaker;
        return *this;
    }

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

template <class T>
class BSTSingletonExplicit {};

class IMovementAvoidanceManager : public BSTSingletonExplicit<IMovementAvoidanceManager> {
public:
    struct AvoidanceData {
        NiPoint3 Location;
        NiPoint3 MovementDirection;
        MovementAvoidancePriority Priority;
        unsigned int ActorID;
        float ActorRadius;
        float MovementSpeed;

        AvoidanceData() {}
        AvoidanceData(const AvoidanceData& other) : Priority(other.Priority)
        {
            Location.x = other.Location.x;
            Location.y = other.Location.y;
            Location.z = other.Location.z;
            MovementDirection.x = other.MovementDirection.x;
            MovementDirection.y = other.MovementDirection.y;
            MovementDirection.z = other.MovementDirection.z;
            ActorID = other.ActorID;
            ActorRadius = other.ActorRadius;
            MovementSpeed = other.MovementSpeed;
        }

        static NiPoint3& Assign(NiPoint3& d, const NiPoint3& s)
        {
            d.x = s.x;
            d.y = s.y;
            d.z = s.z;
            return d;
        }
        AvoidanceData& operator=(const AvoidanceData& other)
        {
            Assign(Location, other.Location);
            Assign(MovementDirection, other.MovementDirection);
            Priority = other.Priority;
            ActorID = other.ActorID;
            ActorRadius = other.ActorRadius;
            MovementSpeed = other.MovementSpeed;
            return *this;
        }
    };

    virtual ~IMovementAvoidanceManager();
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3& arLocation, float afRadius,
                                                            AvoidanceData* apRetArray, unsigned int auiMaxToReturn) const = 0;
};

template <class FirstType, class SecondType>
struct BSTTuple {
    FirstType First;
    SecondType Second;
};



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class FirstType, class SecondType>
    unsigned int Add(FirstType first, SecondType second);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace TupleUtils {
template <class FirstType, class SecondType>
struct SecondObjectSortingFunctor {};
}

template <class T, class Sorter, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& array, const Sorter& sorter,
                                     unsigned int low, unsigned int high);

template <class T, class Sorter, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& array, const Sorter& sorter,
                             unsigned int low, unsigned int high);

class SpinLockGuard {
public:
    explicit SpinLockGuard(BSSpinLock* lock) : pLock(lock)
    {
        pLock->Lock();
    }

    ~SpinLockGuard()
    {
        if (pLock) {
            pLock->Unlock();
        }
    }

private:
    BSSpinLock* pLock;
};



template <class Traits, class Operation>
struct BSTSingletonSDMBase : public Traits, public Operation {};


class MovementAvoidanceManager : public IMovementAvoidanceManager,
                                 public BSTSingletonSDM<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~MovementAvoidanceManager();
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3& arLocation, float afRadius,
                                                            AvoidanceData* apRetArray, unsigned int auiMaxToReturn) const;

private:
    mutable BSSpinLock Lock;
    BSTArray<AvoidanceData, BSTArrayHeapAllocator> HighActors;
};

// The shared array base omits these declarations.
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int capacity,
                   unsigned int count, unsigned int itemSize);

// src: PC_PDB_2019 0x140f24f60
unsigned int MovementAvoidanceManager::GetNClosestActorsWithinRangeOfPoint(
    const NiPoint3& arLocation, float afRadius, AvoidanceData* apRetArray, unsigned int auiMaxToReturn) const
{
    typedef BSTTuple<AvoidanceData, float> ActorAndDistance;
    BSScrapArray<ActorAndDistance> actorsAndSqrDistance;
    actorsAndSqrDistance.heap = 0;
    actorsAndSqrDistance.data = 0;
    actorsAndSqrDistance.capacity = 0;
    BSTArrayBase_ctor(&actorsAndSqrDistance);
    {
        SpinLockGuard guard(&Lock);
        unsigned int count = HighActors.size;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&actorsAndSqrDistance);
        BSTArrayBase_SetAllocSize(&actorsAndSqrDistance, functor, actorsAndSqrDistance.capacity, count, sizeof(ActorAndDistance));
        for (unsigned int i = 0; i < count; i++) {
            const AvoidanceData& actor = static_cast<const AvoidanceData*>(HighActors.data)[i];
            float dx = arLocation.x - actor.Location.x;
            float dy = arLocation.y - actor.Location.y;
            float dz = arLocation.z - actor.Location.z;
            float sqrDistance = dx * dx;
            sqrDistance += dy * dy;
            sqrDistance += dz * dz;
            float reach = actor.ActorRadius + afRadius;
            if (sqrDistance <= reach * reach) {
                actorsAndSqrDistance.Add(actor, sqrDistance);
            }
        }
    }

    TupleUtils::SecondObjectSortingFunctor<AvoidanceData, float> closestActorFirst;
    unsigned int size = actorsAndSqrDistance.size;
    if (size > 1) {
        unsigned int last = size - 1;
        if (last != 0) {
            unsigned int pivot = ArrayPartitionRecursive(actorsAndSqrDistance, closestActorFirst, 0, last);
            if (pivot != 0) {
                ArrayQuickSortRecursive(actorsAndSqrDistance, closestActorFirst, 0, pivot - 1);
            }
            if (pivot < actorsAndSqrDistance.size - 1) {
                ArrayQuickSortRecursive(actorsAndSqrDistance, closestActorFirst, pivot + 1, last);
            }
        }
    }

    unsigned int numToReturn = actorsAndSqrDistance.size;
    if (auiMaxToReturn < numToReturn) {
        numToReturn = auiMaxToReturn;
    }
    for (unsigned int i = 0; i < numToReturn; i++) {
        apRetArray[i] = static_cast<const ActorAndDistance*>(actorsAndSqrDistance.data)[i].First;
    }
    if (actorsAndSqrDistance.data) {
        actorsAndSqrDistance.Deallocate();
        actorsAndSqrDistance.size = 0;
    }
    BSTArrayBase_dtor(&actorsAndSqrDistance);
    return numToReturn;
}
}   // namespace ns_MovementAvoidanceManager_GetNClosestActorsWithinRangeOfPoint
