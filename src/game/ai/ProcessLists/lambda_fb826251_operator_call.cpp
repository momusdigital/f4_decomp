#include "f4_common.h"

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include <new>
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"


// Q4: the cell load state byte; its field is not in the shared headers yet.
inline unsigned char GetCellState(const TESObjectCELL* cell)
{
    return *(reinterpret_cast<const unsigned char*>(cell) + 0x44);
}

// src: PC_PDB_2019
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting() throw(); // Q14: The player-state test does not throw.

    // Q4: the transport and positioning flag bytes; their fields are not in the shared headers yet.
    unsigned char GetTransportFlags() const { return *(reinterpret_cast<const unsigned char*>(this) + 0xdfc); }
    unsigned char GetPositioningFlags() const { return *(reinterpret_cast<const unsigned char*>(this) + 0xdff); }
};

// src: PC_PDB_2019
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    void DeleteThis() { delete this; }

    long refCount;
};

class PathingRequestClosePoint : public BSPathingRequest {}; // src: PC_PDB_2019

// src: PC_PDB_2019
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DeleteThis();
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue*, unsigned int);
inline void BSActorPathingMessageQueue::DeleteThis() { BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }

// src: PC_PDB_2019
template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pointer)
    {
        if (pointer)
            pointer->IncRef();
    }

    static void Release(T* pointer)
    {
        if (pointer && pointer->DecRef() == 0)
            pointer->DeleteThis();
    }
};

// src: PC_PDB_2019
template<class T, template<class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(nullptr) {}

    BSTSmartPointer(T* object) : pointer(object)
    {
        RefCount<T>::Acquire(pointer);
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer)
    {
        RefCount<T>::Acquire(other.pointer);
    }

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pointer);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        return *this = other.pointer;
    }

    BSTSmartPointer& operator=(T* object)
    {
        if (object != pointer)
        {
            T* previous = pointer;
            RefCount<T>::Acquire(object);
            pointer = object;
            RefCount<T>::Release(previous);
        }
        return *this;
    }

    operator T*() const { return pointer; }

private:
    T* pointer;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle; // src: reasoned name
typedef BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> ClosePointRequestPtr; // src: reasoned name
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> PathingRequestPtr; // src: reasoned name
typedef BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> PathingMessageQueuePtr; // src: reasoned name

struct PackageLocationsAwaitingPaths // src: PC_PDB_2019
{
    ActorHandle actor;
    ClosePointRequestPtr request;
    PathingMessageQueuePtr queue;
};

class BSPathManager // src: PC_PDB_2019
{
public:
    static BSPathManager* QInstance() throw(); // Q14: The singleton lookup does not throw.
    bool QIdle() throw(); // Q14: The idle-state test does not throw.
    bool BuildPath(const PathingRequestPtr& request, const PathingMessageQueuePtr& queue, bool runNow) throw(); // Q14: Path scheduling runs without unwinding.
};


// One slot of the handle table: in-use, age and index bits, and the object.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        const unsigned int iBits = arHandle.iBits;
        if (iBits)
        {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            arSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || ((static_cast<T*>(arSmartPointerOut))->m_uiRefCount >> 11) != iIndex)
            {
                arSmartPointerOut = 0;
            }
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return arSmartPointerOut != 0;
    }
};

inline float Health(const ActorValueOwner& owner)
{
    const ActorValueInfo& health = *ActorValue::QInstance().pHEALTH;
    return owner.GetActorValue(health);
}
inline AIProcess* QProcess(Actor* actor) { return actor->pCurrentProcess; }
namespace BSContainer
{
    enum ForEachResult : int { Stop, Continue }; // src: reasoned name
}

void Actor_InitPackageLocations(Actor* actor, bool forceInit) throw(); // Q14: Package initialization runs without unwinding.
void Actor_InitPackageLocations_BSTSmartPointer(Actor* actor, bool forceInit, ClosePointRequestPtr* request) throw(); // Q14: Package initialization runs without unwinding.
void* AllocateDefaultAlignedBytes(size_t size) throw(); // Q14: Allocation failure returns null. // src: PC_PDB_2019
BSActorPathingMessageQueue* BSActorPathingMessageQueue_ctor(void* storage) throw(); // Q14: The queue constructor runs without unwinding.

extern NiPointer<PlayerCharacter> pPlayer; // src: PC_PDB_2019
extern bool TES_bLoadingMenuOpen;
extern BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator> PackageLocationsAwaitingPathsA;

// src: reasoned names for virtual calls missing from the shared declaration.
inline bool IsDead(Actor* actor, bool includeDying)
{
    typedef bool (*IsDeadVirtual)(Actor*, bool);
    return reinterpret_cast<IsDeadVirtual>((*reinterpret_cast<void***>(actor))[192])(actor, includeDying);
}

inline void SetLifeState(Actor* actor, int state)
{
    typedef void (*SetLifeStateVirtual)(Actor*, int);
    reinterpret_cast<SetLifeStateVirtual>((*reinterpret_cast<void***>(actor))[261])(actor, state);
}

// src: reasoned names for form flags and the actor life states used here.
enum FormFlagBit { DeletedBit = 5, DisabledBit = 21 };
inline bool HasFormFlag(unsigned int flags, FormFlagBit bit)
{
    return ((flags >> bit) & 1) != 0;
}

enum LifeState { Dead = 2, Unconscious = 3 };

// src: reasoned name from the per-actor package initialization and path queue at 0x140f137e0.
BSContainer::ForEachResult InitializeActorPackageLocation(
    const struct InitializePackageLocations*, const ActorHandle& iter, bool& abRemove)
{
    bool queued = false;
    NiPointer<Actor> spactor;
    bool& remove = abRemove;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(iter, spactor);
    AIProcess* process = nullptr;
    Actor* actor = spactor;
    if (actor &&
        !HasFormFlag(actor->iFormFlags, DisabledBit) &&
        (!actor->pParentCell || GetCellState(actor->pParentCell) != 2))
    {
        if (!IsDead(actor, false) && actor->nLifeState != Unconscious)
        {
            if (HasFormFlag(actor->iFormFlags, DeletedBit) || !actor->data.pObjectReference ||
                !(Health(*actor) > 0.0f))
            {
                SetLifeState(actor, Dead);
            }
            else if (TES_bLoadingMenuOpen || pPlayer->IsSleepingorResting())
            {
                Actor_InitPackageLocations(actor, false);
            }
            else
            {
                ClosePointRequestPtr sptr;
                Actor_InitPackageLocations_BSTSmartPointer(actor, false, &sptr);
                if (sptr)
                {
                    PackageLocationsAwaitingPaths data;
                    data.request = sptr;
                    data.actor = iter;

                    void* storage = AllocateDefaultAlignedBytes(0x38);
                    BSActorPathingMessageQueue* queue = storage ? BSActorPathingMessageQueue_ctor(storage) : nullptr;
                    data.queue = queue;

                    bool runNow = true;
                    if ((pPlayer->GetPositioningFlags() & 0x10) || (pPlayer->GetTransportFlags() & 8))
                        runNow = BSPathManager::QInstance()->QIdle();

                    bool built = BSPathManager::QInstance()->BuildPath(PathingRequestPtr(sptr), data.queue, runNow);
                    if (built)
                    {
                        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&PackageLocationsAwaitingPathsA);
                        unsigned int index = PackageLocationsAwaitingPathsA.AddUninitialized(
                            allocator, PackageLocationsAwaitingPathsA.capacity, sizeof(PackageLocationsAwaitingPaths));
                        if (index != static_cast<unsigned int>(-1))
                        {
                            auto entry = static_cast<PackageLocationsAwaitingPaths*>(PackageLocationsAwaitingPathsA.data) + index;
                            if (entry)
                                new (entry) PackageLocationsAwaitingPaths(data);
                        }
                        queued = true;
                    }
                }
            }
        }
        remove = true;
    }
    else if (!actor)
    {
        remove = true;
    }

    if (remove && !queued)
    {
        process = actor ? QProcess(actor) : nullptr;
        if (process)
            process->InitializingPosition = false;
    }

    return BSContainer::Continue;
}
