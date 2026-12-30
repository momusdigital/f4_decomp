#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <new>
#include "shared/CombatMember.h"
#include "types/CombatEventSource.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class BSSpinLockReleaseGuard
{
public:
    explicit BSSpinLockReleaseGuard(BSSpinLock& lock)
        : pLock(lock.owningThread == GetCurrentThreadId() ? &lock : 0)
    {
        if (pLock)
            pLock->Unlock();
    }
    ~BSSpinLockReleaseGuard()
    {
        if (pLock)
            pLock->Lock();
    }

private:
    BSSpinLock* pLock;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    struct iterator {
        T* ptr;
        explicit iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(QBuffer())); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(QBuffer()) + size); }

    ~BSScrapArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T, class Allocator>
static void ArrayClear(BSTArray<T, Allocator>& arr)
{
    if (arr.QBuffer())
        arr.size = 0;
}

template <class T, class Allocator>
static void ArrayReserve(BSTArray<T, Allocator>& arr, uint32_t newSize)
{
    if (newSize > arr.QAllocSize())
        arr.SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(&arr), arr.QAllocSize(), newSize, sizeof(T));
}

template <class T, class Allocator>
static uint32_t ArrayAdd(BSTArray<T, Allocator>& arr, const T& item)
{
    const uint32_t index = arr.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&arr), arr.QAllocSize(), sizeof(T));
    if (index != 0xFFFFFFFF)
        new (static_cast<T*>(arr.QBuffer()) + index) T(item);
    return index;
}


class CombatGroup
{
public:
    uint32_t GetMemberCount() const { return MemberArray.size; }

    uint8_t pad00[0x20];
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
};


class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
};

struct PartnerScore
{
    ActorHandle hActor;
    float fScore;
};

struct PartnerScorer
{
    Actor& rActor;
    float& fmaxDistanceSquared;
    CombatFlagsT<int>& aFlags;
    BSScrapArray<PartnerScore>& partnerScoreArray;
};

int CombatGroup_ForEachActiveMemberT_lambda_be87cff8(const CombatGroup* group, const PartnerScorer& arFunctor, Actor* apIgnoreMember);

class CombatTacticalUtilities
{
public:
    // src: PC_PDB_2019 0x1409b5e40
    static bool FindPartner(Actor& arActor, float afDistance, CombatFlagsT<int> aFlags, BSTArray<ActorHandle, BSTArrayHeapAllocator>& arPartnerArray);
};

// src: PC_PDB_2019 0x1409b5e40
bool CombatTacticalUtilities::FindPartner(Actor& arActor, float afDistance, CombatFlagsT<int> aFlags, BSTArray<ActorHandle, BSTArrayHeapAllocator>& arPartnerArray)
{
    ArrayClear(arPartnerArray);

    CombatController* pController = arActor.pCombatController;
    float fmaxDistanceSquared = afDistance * afDistance;
    if (pController && pController->pCombatGroup->GetMemberCount() > 1) {
        BSSpinLockReleaseGuard release(pController->Lock);

        BSScrapArray<PartnerScore> partnerScoreArray;
        PartnerScorer scorer = { arActor, fmaxDistanceSquared, aFlags, partnerScoreArray };
        CombatGroup_ForEachActiveMemberT_lambda_be87cff8(pController->pCombatGroup, scorer, &arActor);

        ArrayReserve(arPartnerArray, arPartnerArray.size + partnerScoreArray.size);

        for (const PartnerScore& score : partnerScoreArray)
            ArrayAdd(arPartnerArray, score.hActor);
    }

    return arPartnerArray.size != 0;
}
