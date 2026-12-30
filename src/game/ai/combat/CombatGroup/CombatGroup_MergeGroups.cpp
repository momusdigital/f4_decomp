#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "Actor.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include <new>
#include <functional>
#include <type_traits>
#include "shared/HandleManager.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/CombatBlackboard.h"
#include "types/CombatTarget.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatGroupDetectionListener.h"

// src: PC_PDB_2019 0x141026dc0
class CombatGroup;
class CombatCluster : public NiRefObject {};
template<> class BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLOSGridMap* pPtr;
};


class CombatGroupMergedEvent
{
public:
    CombatGroupMergedEvent(CombatGroup* newGroup, CombatGroup* oldGroup)
        : pNewGroup(newGroup), pOldGroup(oldGroup) {}
    CombatGroup* pNewGroup;
    CombatGroup* pOldGroup;
};

class CombatEventSource
{
protected:
    template<class T> bool NotifyInternal(T&) throw();  // Q14: nonthrowing notification
};

class CombatController : public CombatEventSource
{
public:
    void Notify(const CombatGroupMergedEvent& event) { NotifyInternal(event); }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DoorHandle;

template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21,5> > Handle;
    static bool GetSmartPointer(Handle& handle, NiPointer<T>& out) throw();
    static bool GetSmartPointer(const Handle& handle, NiPointer<T>& out) throw();
};
struct RefHandleEntry {
    unsigned int state;
    BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// src: PC_PDB_2019 0x140023740
template<> inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    Handle& handle, NiPointer<Actor>& out) throw()
{
    if (handle.iBits) {
        unsigned int index = handle.iBits & 0x1fffff;
        unsigned int generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor*>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != generation ||
            (out->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else {
        out = 0;
    }
    return out != 0;
}

// src: PC_PDB_2019 0x14000ac90
template<> inline bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const Handle& handle, NiPointer<TESObjectREFR>& out) throw()
{
    if (handle.iBits) {
        unsigned int index = handle.iBits & 0x1fffff;
        unsigned int generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != generation ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else {
        out = 0;
    }
    return out != 0;
}

// src: reasoned from the resolved actor stored alongside its owning reference
template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const ActorHandle& handle)
    {
        ActorHandle copy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(copy, owner);
        pointer = owner;
    }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }
private:
    NiPointer<T> owner;
    T* pointer;
};


class CombatMember
{
public:
    ActorHandle hActor;
    std::aligned_storage<20, 4>::type memberData;
};


class CombatSearchLocation
{
public:
    enum TYPE { kUnknown };
    BGSWorldLocation location;
    ActorHandle hActor;
    TYPE type;
    AITimeStamp time;
    float radius;
    unsigned int flags;
};

class CombatSearchDoor
{
public:
    DoorHandle hDoor;
    AITimeStamp time;
    bool searched;
    bool disabled;
};

extern float AITimer_fTimer;
extern const float real_ff7fffff;
extern const float real_7f7fffff;

// src: PC_PDB_2019 0x141026dc0
class CombatGroup
{
public:
    static bool MergeGroups(CombatGroup* apCombatGroup1, CombatGroup* apCombatGroup2);
    static bool CanMergeGroups(CombatGroup*, CombatGroup*);
    bool CopyMember(const CombatMember&);
    bool CopyTarget(const CombatTarget&);
    void AddSearchLocation(Actor*, const BGSWorldLocation&, CombatSearchLocation::TYPE, float, float) throw();  // Q14: nonthrowing search update
    void AddSearchDoor(TESObjectREFR*) throw();  // Q14: nonthrowing search update
    void RemoveAllMembers();

    void NotifyMembers(const CombatGroupMergedEvent& event)
    {
        for (unsigned int i = 0; i < MemberArray.size; ++i) {
            const CombatMember& member = static_cast<CombatMember*>(MemberArray.data)[i];
            CombatHandlePtr<Actor> spactor(member.hActor);
            if (spactor && spactor->pCombatController)
                spactor->pCombatController->Notify(event);
        }
    }

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    ActorHandle hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141026dc0
bool CombatGroup::MergeGroups(CombatGroup* apCombatGroup1, CombatGroup* apCombatGroup2)
{
    bool canMerge = CanMergeGroups(apCombatGroup1, apCombatGroup2);
    if (canMerge) {
        bool first = apCombatGroup1->MemberArray.size > apCombatGroup2->MemberArray.size ||
            (apCombatGroup1->MemberArray.size == apCombatGroup2->MemberArray.size &&
             AITimer_fTimer - apCombatGroup1->UpdateTimer.fStartTime >
             AITimer_fTimer - apCombatGroup2->UpdateTimer.fStartTime);
        CombatGroup* pnewGroup = first ? apCombatGroup1 : apCombatGroup2;
        CombatGroup* oldGroup = first ? apCombatGroup2 : apCombatGroup1;

        for (unsigned int i = 0; i < oldGroup->MemberArray.size; ++i)
            pnewGroup->CopyMember(static_cast<CombatMember*>(oldGroup->MemberArray.data)[i]);
        for (unsigned int i = 0; i < oldGroup->TargetArray.size; ++i)
            pnewGroup->CopyTarget(static_cast<CombatTarget*>(oldGroup->TargetArray.data)[i]);

        if (oldGroup->cCombatMusicState != -1)
            pnewGroup->cCombatMusicState = oldGroup->cCombatMusicState;

        if (pnewGroup->uiSearchCount > 0 && oldGroup->uiSearchCount > 0) {
            unsigned int i = 0;
            if (oldGroup->SearchLocations.size > 0) {
                const float minTime = real_ff7fffff;
                do {
                    const CombatSearchLocation& search = static_cast<CombatSearchLocation*>(oldGroup->SearchLocations.data)[i];
                    CombatHandlePtr<Actor> spactor(search.hActor);
                    Actor* actor = spactor;
                    if (actor && search.time.fTimeStamp > minTime && !(search.time.fTimeStamp >= real_7f7fffff)) {
                        AITimeStamp time = search.time;
                        const float timestamp = time.fTimeStamp;  // Q14: pass the copied scalar as the last search argument.
                        pnewGroup->AddSearchLocation(actor, search.location, search.type, search.radius, timestamp);
                    }
                } while (++i < oldGroup->SearchLocations.size);
            }
            for (unsigned int j = 0; j < oldGroup->SearchTeleportDoors.size; ++j) {
                const CombatSearchDoor& door = static_cast<CombatSearchDoor*>(oldGroup->SearchTeleportDoors.data)[j];
                NiPointer<TESObjectREFR> spdoor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(door.hDoor, spdoor);
                if (spdoor && !door.disabled && !door.searched)
                    pnewGroup->AddSearchDoor(spdoor);
            }
        }

        typedef NiPointer<CombatCluster> ClusterPtr;
        ClusterPtr* begin;
        ClusterPtr* end;
        if (!oldGroup->ClusterArray.size)
            begin = 0;
        else
            begin = static_cast<ClusterPtr*>(oldGroup->ClusterArray.data);
        if (!oldGroup->ClusterArray.size)
            end = 0;
        else
            end = static_cast<ClusterPtr*>(oldGroup->ClusterArray.data) + oldGroup->ClusterArray.size;
        // Q14: keep the destination by reference throughout the cluster traversal.
#ifdef __clang__
        struct { CombatGroup** p; CombatGroup*& get() const { return *p; } } destination = { &pnewGroup };
#else
        auto destination = std::ref(pnewGroup);
#endif
        for (ClusterPtr* it = begin; it != end; ++it) {
            CombatCluster* cluster = *it;
            BSTArray<ClusterPtr, BSTArrayHeapAllocator>& clusters = destination.get()->ClusterArray;
            unsigned int index;
            {
                // Q14: use the concrete allocator for the duration of the growth call.
                typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Allocator;
                std::aligned_storage<sizeof(Allocator), __alignof(Allocator)>::type storage;
                Allocator& allocator = *new (&storage) Allocator(&clusters);
                index = clusters.AddUninitialized(allocator, clusters.capacity, sizeof(ClusterPtr));
                allocator.Allocator::~Allocator();
            }
            if (index == UINT32_MAX)
                continue;
            ClusterPtr* slot = static_cast<ClusterPtr*>(clusters.data) + index;
            if (slot)
                new (slot) ClusterPtr(cluster);
        }

        pnewGroup->pCombatBlackboard->Merge(*oldGroup->pCombatBlackboard);
        pnewGroup->NotifyMembers(CombatGroupMergedEvent(pnewGroup, oldGroup));
        oldGroup->RemoveAllMembers();
    }
    return canMerge;
}
