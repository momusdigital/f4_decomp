#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSPINLOCK_INLINE_LOCK
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <math.h>
#include <new>
#include "shared/HandleManager.h"
#include "shared/ArrayEqualFunctor.h"

extern __declspec(thread) uint32_t etMemContextS;

// Saves the thread's memory-context id, sets a new one and restores it on exit.
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

struct ActorRefBase {
    virtual ~ActorRefBase();
    uint8_t pad08[0x18];
};

class Actor : public ActorRefBase, public BSHandleRefObject {
public:
    const NiPoint3& GetLocationOnActor() const;
};

class PlayerCharacter : public Actor {
public:
    uint8_t pad30[0x98];
    float fHeading;  // +0xc8
};

extern NiPointer<PlayerCharacter> pPlayer;
extern uint64_t appTimer_uiLastTime;
extern uint32_t uDirectionalHitIndicatorLifespan_uValue_str;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const ActorHandle& arHandle, NiPointer<Actor>& arOutPtr) {
        arOutPtr = 0;
        uint32_t uiBits = arHandle.iBits;
        if (!uiBits)
            return false;
        uint32_t uiIdx = uiBits & 0x1fffff;
        uint32_t uiLimit = uDirectionalHitIndicatorLifespan_uValue_str;
        if (uiIdx >= uiLimit)
            return false;
        PlayerCharacter* pBase = pPlayer;
        if (!pBase)
            return false;
        Actor* pFound = 0;
        for (uint32_t i = 0; i < uiLimit; ++i) {
            if ((i ^ uiIdx) == 0) {
                pFound = pBase;
                if (appTimer_uiLastTime > i)
                    break;
            }
        }
        if (!pFound)
            return false;
        arOutPtr = pFound;
        return true;
    }
};

// src: PC_PDB_2019 (HUDDirectionalHitIndicatorData, 0x18 bytes)
struct HUDDirectionalHitIndicatorData {
    uint64_t uiTimestamp;  // +0x00
    float fAngle;          // +0x08
    float fAlpha;          // +0x0c
    ActorHandle hActor;    // +0x10
    bool bNew;             // +0x14
};

struct PendingHit {
    uint64_t uiTimestamp;  // +0x00
    ActorHandle hActor;    // +0x08
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    struct iterator {
        T* ptr;
        iterator() : ptr(0) {}
        explicit iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    bool empty() const { return this->size == 0; }

    void clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    T* AddUninitialized() {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            idx = BSTArrayBase::AddUninitialized(static_cast<BSTArrayBase::IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        }
        if (idx == 0xffffffff)
            return 0;
        return static_cast<T*>(this->data) + idx;
    }

    template <class U, class DestAllocator>
    bool CopyTo(BSTArray<U, DestAllocator>& arDest) const;
    void push_back(const T& arItem) {
        T* pItem = AddUninitialized();
        if (pItem) {
            pItem->fAngle = arItem.fAngle; pItem->fAlpha = arItem.fAlpha; pItem->uiTimestamp = arItem.uiTimestamp; pItem->hActor = arItem.hActor; pItem->bNew = arItem.bNew;
        }
    }
};

template <class T, class Eq, class A1, class A2>
bool CompareArrays(const BSTArray<T, A1>& arA, const BSTArray<T, A2>& arB, const Eq& arEq);

class DirectionalHitIndicatorResultEvent;

template <class T>
struct OptionalStorage {
    bool QEqual(const T& arOther) const {
        ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData> kEq;
        return bHasValue && CompareArrays(arOther, kData, kEq);
    }
    bool Set(const T& arOther) {
        const bool bHad = bHasValue;
        const bool bChanged = !QEqual(arOther);
        if (bChanged) {
            if (bHad)
                arOther.CopyTo(kData);
            else {
                new (&kData) T(arOther);
                bHasValue = true;
            }
        }
        return bChanged;
    }
    T kData;
    bool bHasValue;
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    bool QHasValue() const;
    bool QHasValueLocked() {
        BSAutoLock<BSSpinLock> kAutoLock(kLock);
        return kValue.bHasValue;
    }
    void SetValue(const BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>& arValue) {
        BSAutoLock<BSSpinLock> kAutoLock(kLock);
        if (kValue.Set(arValue))
            BroadcastEvent();
    }
    void ClearValue();
    void BroadcastEvent();

    OptionalStorage<BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> > kValue;  // +0x08 (+0x18 on owner; bool at +0x30)
    BSSpinLock kLock;                                                                           // +0x28 (+0x38 on owner)
};

// src: PC_PDB_2019 0x140a26f60
class HUDDirectionalHitIndicatorDataModel {
public:
    void UpdateHUDModel();

    uint8_t pad00[0x10];                                                      // +0x00
    BSTValueEventSource<DirectionalHitIndicatorResultEvent> kEventSource;     // +0x10
    BSTArray<PendingHit, BSTArrayHeapAllocator> kPendingHits;                 // +0x40
    uint8_t pad58[0x1c];                                                      // +0x58
    bool bEnabled;                                                            // +0x74
};

void HUDDirectionalHitIndicatorDataModel::UpdateHUDModel() {
    MemoryContextScope kMemScope(0x42);

    if (bEnabled && (kEventSource.QHasValueLocked() || !kPendingHits.empty())) {
        const float playerTheta = pPlayer->fHeading;
        const float& fPlayerHeading = playerTheta;
        const NiPoint3& rPlayerPos = pPlayer->GetLocationOnActor();
        BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> newData;

        if (kEventSource.QHasValue() && kEventSource.kValue.kData.size) {
            BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::iterator it(static_cast<HUDDirectionalHitIndicatorData*>(kEventSource.kValue.kData.data));
            BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::iterator oend(static_cast<HUDDirectionalHitIndicatorData*>(kEventSource.kValue.kData.data) + kEventSource.kValue.kData.size);
            const BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::iterator& rOend = oend;
            for (; it != rOend; ++it) {
                bool bFound = false;
                BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator pit = kPendingHits.begin();
                BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator pend = kPendingHits.end();
                for (; pit != pend; ++pit) {
                    const BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator& rPit1 = pit;
                    if (rPit1->hActor == it->hActor) {
                        bFound = true;
                        break;
                    }
                }
                if (bFound)
                    continue;

                if (appTimer_uiLastTime - it->uiTimestamp >= uDirectionalHitIndicatorLifespan_uValue_str)
                    continue;

                NiPointer<Actor> spactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(it->hActor, spactor);
                if (!spactor)
                    continue;
                {
                    ActorHandle hActor = it->hActor;
                    const ActorHandle& rH = hActor;
                    HUDDirectionalHitIndicatorData newHit;
                    newHit.uiTimestamp = it->uiTimestamp;
                    const float fAge = static_cast<float>(appTimer_uiLastTime - newHit.uiTimestamp) / static_cast<float>(uDirectionalHitIndicatorLifespan_uValue_str);
                    if (fAge < 0.5f) {
                        newHit.fAlpha = 100.0f;
                    } else {
                        const float fT = fAge - 0.5f;
                        newHit.fAlpha = (1.0f - fT * fT * 4.0f) * 100.0f;
                    }
                    const NiPoint3& rActorPos = spactor->GetLocationOnActor();
                    const float fDx = rActorPos.x - rPlayerPos.x;
                    const float fDy = rActorPos.y - rPlayerPos.y;
                    const float fDz = rActorPos.z - rPlayerPos.z;
                    if (fDx * fDx + fDy * fDy + fDz * fDz == 0.0f) {
                        newHit.fAngle = 0.0f;
                    } else {
                        newHit.fAngle = -atan2f(fDy, fDx) - fPlayerHeading;
                    }
                    newHit.hActor = rH;
                    newHit.bNew = false;
                    newData.push_back(newHit);
                }
            }
        }

        BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator pit = kPendingHits.begin();
        BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator pend2 = kPendingHits.end();
        for (; pit != pend2; ++pit) {
            const BSTArray<PendingHit, BSTArrayHeapAllocator>::iterator& rPit = pit;
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(rPit->hActor, spactor);
            if (!spactor)
                continue;
            {
                    ActorHandle hActor = rPit->hActor;
                    const ActorHandle& rH = hActor;
                    HUDDirectionalHitIndicatorData newHit;
                    newHit.uiTimestamp = rPit->uiTimestamp;
                    const float fAge = static_cast<float>(appTimer_uiLastTime - newHit.uiTimestamp) / static_cast<float>(uDirectionalHitIndicatorLifespan_uValue_str);
                    if (fAge < 0.5f) {
                        newHit.fAlpha = 100.0f;
                    } else {
                        const float fT = fAge - 0.5f;
                        newHit.fAlpha = (1.0f - fT * fT * 4.0f) * 100.0f;
                    }
                    const NiPoint3& rActorPos = spactor->GetLocationOnActor();
                    const float fDx = rActorPos.x - rPlayerPos.x;
                    const float fDy = rActorPos.y - rPlayerPos.y;
                    const float fDz = rActorPos.z - rPlayerPos.z;
                    if (fDx * fDx + fDy * fDy + fDz * fDz == 0.0f) {
                        newHit.fAngle = 0.0f;
                    } else {
                        newHit.fAngle = -atan2f(fDy, fDx) - fPlayerHeading;
                    }
                    newHit.hActor = rH;
                    newHit.bNew = true;
                    newData.push_back(newHit);
            }
        }

        kEventSource.SetValue(newData);
    } else {
        kEventSource.ClearValue();
    }

    kPendingHits.clear();
}
