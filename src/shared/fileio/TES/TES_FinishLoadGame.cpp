// src: fnv_decomp src/fallout_shared/tes.cpp:3121 TES::FinishLoadGame
// src: PC_PDB_2019 0x1400fc840
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AIProcess.h"
#include "NiPointer.h"
#include <intrin.h>
#include <new>
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "NiAVObject.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/GridCell.h"

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class GridDistantArray;
class PositionPlayerEvent;
class TESObjectCELL;
class TESWorldSpace;
namespace BSResource { namespace Archive2 {
    struct StreamOpenedEvent;
}}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t initialSize) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, initialSize, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    uint32_t Find(const T& item) const {
        uint32_t index = static_cast<uint32_t>(-1);
        const uint32_t count = size;
        for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
    uint32_t Add(const T& item) {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != static_cast<uint32_t>(-1)) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot) {
                new (slot) T(item);
            }
        }
        return index;
    }
    void AddUnique(const T& item) {
        if (Find(item) == static_cast<uint32_t>(-1)) {
            Add(item);
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 LoadedAreaBound (0x50 bytes)
class LoadedAreaBound {
public:
    void Clear(); // 0x140637140
};

// src: PC_PDB_2019 TESWorldSpace (0x2d0 bytes)
class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell(); // 0x1404968a0
};

namespace TESObjectREFR_Events {
    void SendInitScript(const NiPointer<TESObjectREFR>& arRef);
    void SendObjectLoaded(uint32_t aFormID, bool abLoaded);
    void SendCellFullyLoaded(TESObjectCELL* apCell);
}

// src: PC_PDB_2019 0x1400244d0 (BSSpinLock::Lock, bscore/bsspinlock.h lines 87-105)
struct SpinWait {
    SpinWait() : count(0) {}
    void operator()() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    uint32_t count;
};

static inline void SpinLockAcquire(BSSpinLock& lock) {
    uint32_t tid = GetCurrentThreadId();
    long* lockPtr = reinterpret_cast<long*>(const_cast<uint32_t*>(&lock.lockCount));
    if (lock.owningThread == tid) {
        _InterlockedIncrement(lockPtr);
    } else {
        SpinWait wait;
        while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
            wait();
        }
        lock.owningThread = tid;
        _mm_mfence();
    }
}

// src: PC_PDB_2019 TESObjectCELL (0xf0 bytes)
class TESObjectCELL {
public:
    void ResetSounds(); // 0x1403b88d0
    uint8_t pad_00[0x44];
    uint8_t cCellState; // 0x44
    uint8_t pad_45[0x2b];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA; // 0x70
    uint8_t pad_88[0x38];
    BSSpinLock kSpinLock; // 0xc0
};


// src: PC_PDB_2019 GridCellArray (0x68 bytes)
class GridCellArray {
public:
    GridCell* Get(uint32_t x, uint32_t y) const; // 0x1401d2d00

    uint8_t pad_00[0x10];
    uint32_t iDimension; // 0x10
};

// src: PC_PDB_2019 TES (0x138 bytes)
class TES :
    public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
    public BSTEventSink<PositionPlayerEvent> {
public:
    void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GridDistantArray* pGridDistantA; // 0x10
    GridCellArray* pGridCellA; // 0x18
    uint8_t pad_20[0x38];
    TESObjectCELL* pInteriorCell; // 0x58
    TESObjectCELL** pInteriorBuffer; // 0x60
    TESObjectCELL** pExteriorBuffer; // 0x68
    uint8_t pad_70[0x68];
    TESWorldSpace* pWorldSpace; // 0xd8
    uint8_t pad_e0[0x50];
    NiPointer<LoadedAreaBound> spLoadedAreaBound; // 0x130
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 BSTArrayConstIterator<TESObjectCELL *> (0x8 bytes)
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    // src: PC_PDB_2019 0x140106480
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent; // 0x0
};

// src: PC_PDB_2019 BSTArrayIterator<TESObjectCELL *> (0x8 bytes)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
};

template <class T>
struct HeapArrayView : public BSTArray<T, BSTArrayHeapAllocator> {
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};



// src: PC_PDB_2019 0x14000ab60
// Q14: GetSmartPointer's initially empty NiPointer<TESObjectREFR>& output
// is represented by its single pointer. The caller adopts the acquired reference.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& aHandle, TESObjectREFR*& apSmartPointerOut);

// src: PC_PDB_2019 0x14000a080
template <class Interface> class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(RefHandle& handle) {
        T* resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, resolved);
        m_pObject = resolved;
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefPointer;

namespace BGSAnimationSystemUtils {
    bool InitializeActorInstant(Actor& arActor, bool abForce);
}

extern SettingT<INISettingCollection> iInteriorBufferSize;
extern int iExteriorBufferSize_uValue_str;
extern HeapArrayView<TESObjectCELL*> TransitionCellA;
extern HeapArrayView<RefHandle> LoadedQueuedRefArray;
extern TES* tes_2;
extern void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* apCell);
extern bool TESObjectREFR_TracksLoadEvents(const TESObjectREFR* apRef);
extern bool IAnimationGraphManagerHolder_RevertAnimationGraphManager(IAnimationGraphManagerHolder* apHolder, bool abKeepState);
extern void AIProcess_InitActorAnimPose(AIProcess* apProcess, Actor* apActor);

// src: PC_PDB_2019 0x140405e50 (TESObjectREFR::Get3D)
typedef NiAVObject* (*Get3DFn)(const TESObjectREFR*);
const unsigned int get3DSlot = 140;

void TES::FinishLoadGame(BGSLoadGameBuffer*) {
    for (int i = 0; i < iInteriorBufferSize.uValue.i; ++i) {
        TESObjectCELL* cell = pInteriorBuffer[i];
        if (cell) {
            int state = cell->cCellState;
            if (state >= 6 && state <= 8) {
                cell->ResetSounds();
            }
        }
    }
    for (int j = 0; j < iExteriorBufferSize_uValue_str; ++j) {
        TESObjectCELL* cell = pExteriorBuffer[j];
        if (cell) {
            int state = cell->cCellState;
            if (state >= 6 && state <= 8) {
                cell->ResetSounds();
            }
        }
    }
    if (pWorldSpace) {
        TESObjectCELL* skyCell = pWorldSpace->GetSkyCell();
        if (skyCell) {
            skyCell->ResetSounds();
        }
    }
    spLoadedAreaBound->Clear();

    for (TESObjectCELL* cell : TransitionCellA) {
        if (cell) {
            SpinLockAcquire(cell->kSpinLock);
            for (int k = cell->ReferencesA.size - 1; k >= 0; --k) {
                const NiPointer<TESObjectREFR>& ref = static_cast<NiPointer<TESObjectREFR>*>(cell->ReferencesA.data)[k];
                if (ref) {
                    TESObjectREFR_Events::SendInitScript(ref);
                }
            }
            cell->kSpinLock.Unlock();
        }
    }

    BSScrapArray<TESObjectCELL*> loadedCellArray(32);
    for (uint32_t i = 0; i < LoadedQueuedRefArray.size; ++i) {
        RefPointer spref(static_cast<RefHandle*>(LoadedQueuedRefArray.data)[i]);
        TESObjectREFR* ref = spref;
        if (ref) {
            if (ref->pParentCell && (*reinterpret_cast<Get3DFn* const*>(ref))[get3DSlot](ref)) {
                if (TESObjectREFR_TracksLoadEvents(ref)) {
                    TESObjectREFR_Events::SendObjectLoaded(ref->GetFormID(), true);
                }
                TESObjectCELL* const parentCell = ref->pParentCell;
                loadedCellArray.AddUnique(parentCell);
                Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                // Q14: Leave through the smart pointer destructor when no pose needs initialization.
                if (!actor || !actor->pCurrentProcess) {
                    continue;
                }
                IAnimationGraphManagerHolder_RevertAnimationGraphManager(actor, true);
                BGSAnimationSystemUtils::InitializeActorInstant(*actor, true);
                AIProcess_InitActorAnimPose(actor->pCurrentProcess, actor);
            }
        }
    }

    for (uint32_t i = 0; i < loadedCellArray.size; ++i) {
        TESObjectREFR_Events::SendCellFullyLoaded(loadedCellArray[i]);
    }

    TES* tes = tes_2;
    if (tes->pInteriorCell) {
        TESObjectCELL_SetAllRefsLoaded(tes->pInteriorCell);
    } else {
        GridCellArray* grid = tes->pGridCellA;
        for (uint32_t x = 0; x < grid->iDimension; ++x) {
            for (uint32_t y = 0; y < grid->iDimension; ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->pCell;
                if (cell && cell->cCellState == 8) {
                    TESObjectCELL_SetAllRefsLoaded(cell);
                }
            }
        }
        if (tes->pWorldSpace) {
            TESObjectCELL* skyCell = tes->pWorldSpace->GetSkyCell();
            if (skyCell && skyCell->cCellState == 8) {
                TESObjectCELL_SetAllRefsLoaded(skyCell);
            }
        }
    }

    LoadedQueuedRefArray.Clear();
}

