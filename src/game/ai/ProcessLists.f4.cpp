// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimer.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <float.h>
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "Actor.h"
#include "AIProcess.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <type_traits>
#include <stddef.h>
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <utility>
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include "shared/BSSemaphore.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/NiTFlags.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "shared/FACTION_RANK.h"
#include "BSTEventSource.h"
#include "ActorState.h"
#include "BSTSingletonImplicit.h"
#include "ActorPackage.h"
#include "TESFileContainer.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ActorHandle.h"
#include "shared/SyncQueueObj.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/ReferenceEffectController.h"
#include "types/ScrapHeap.h"
#include "types/BSTempEffect.h"
#include "types/TaskQueueInterface.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BGSLightingTemplate.h"
#include "types/PositionPlayerEvent.h"
#include "types/TESFullName.h"
#include "types/INTERIOR_DATA.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/Crime.h"
#include "types/MuzzleFlash.h"
#include "types/Calendar.h"
#include "types/BGSLocation.h"
#include "types/CombatController.h"
#include "types/TESObject.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObjectCELL.h"
#include "types/TESFaction.h"
#include "types/TESPackage.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESActorBaseData.h"
#include "types/PackageLocation.h"
#include "types/BSSemaphoreBase.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "OBJ_REFR.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiUpdateData.h"
#include "types/NiAlphaProperty.h"
#include "types/BGSParticleObjectCloneTask.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/MenuTopicManager.h"
#include "types/VATS.h"
#include "types/PlayerCamera.h"
#include "types/ExtraDataList.h"
#include "types/TESEffectShader.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/PackageTarget.h"
#include "types/PACKAGE_DATA.h"
#include "enums/BSContainer.h"
#include "enums/PTYPE.h"
#include "enums/PackageNS.h"

// @f4 0x140f03a20  game/ai/ProcessLists.cpp:2606
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_ChangeProcessLevel {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace
{
    // Q14: spin-wait counter matching the inlined BSSpinLock::Lock (0x1400244d0) register allocation.
    struct SpinLockWaiter
    {
        uint32_t count;

        SpinLockWaiter() : count(0) {}

        void Wait()
        {
            if (count < 10000)
            {
                ++count;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    };

    // Inlined body of BSSpinLock::Lock (0x1400244d0), written as a free helper so BSSpinLock is not modified.
    inline void AcquireSpinLock(BSSpinLock& arLock)
    {
        const uint32_t currentThread = GetCurrentThreadId();
        if (arLock.owningThread == currentThread)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)));
        }
        else
        {
            SpinLockWaiter waiter;
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)), 1, 0) != 0)
            {
                waiter.Wait();
            }
            arLock.owningThread = currentThread;
            _mm_mfence();
        }
    }
}

class TESWorldSpace;
class TESObjectCELL;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray() { Clear(true); }

    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = this->size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
            {
                this->Deallocate();
            }
            this->size = 0;
        }
    }
};


enum BSEventNotifyControl
{
    kContinue = 0,
    kStop = 1
};

// src: PC_PDB_2019 (ProcessLists, bases BSTEventSink<PositionPlayerEvent> and BSTSingletonSDM)
class ProcessLists
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~ProcessLists();
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>* apSource);

    void ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeLevel, bool abForceLastSeenTime);
    void AddActorToTempChangeList(Actor* apActor);

    static ProcessLists* GetSingleton();
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

inline ProcessLists* ProcessLists::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ProcessLists;
}

namespace
{
    // src: PC_PDB_2019 (ChangeProcessLevelFunctor, 0x28 bytes)
    struct ChangeProcessLevelFunctor
    {
        ChangeProcessLevelFunctor(bool abChangeLevel, bool abForceLastSeenTime)
            : bStartOver(false)
            , bForceLastTimeSeen(abForceLastSeenTime)
            , bChangeLevel(abChangeLevel)
        {
        }

        BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef);
        bool QStartOver() const { return bStartOver; }

        BSScrapArray<Actor*> ActorForTempchange;
        bool bStartOver;
        bool bForceLastTimeSeen;
        bool bChangeLevel;
    };
}


// src: PC_PDB_2019 (TESObjectCELL, 0xf0 bytes; ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachReference(TFunctor& aFunctor)
    {
        AcquireSpinLock(kSpinLock);
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0 && eResult == BSContainer::Continue; --i)
        {
            NiPointer<TESObjectREFR>& rRef = static_cast<NiPointer<TESObjectREFR>*>(ReferencesA.QBuffer())[static_cast<unsigned int>(i)];
            eResult = aFunctor(rRef);
        }
        kSpinLock.Unlock();
        return eResult;
    }

    BSSpinLock GrassCreateLock;                                                              // 0x30
    BSSpinLock GrassTaskLock;                                                                // 0x38
    unsigned short sCellFlags;                                                               // 0x40
    unsigned short sCellGameFlags;                                                           // 0x42
    unsigned char cCellState;                                                                // 0x44
    bool bAutoWaterLoaded;                                                                   // 0x45
    bool bCellDetached;                                                                      // 0x46
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;            // 0x48
    INTERIOR_DATA* pCellData;                                                                         // 0x50
    TESObjectLAND* pCellLand;                                                                // 0x58
    float fWaterHeight;                                                                      // 0x60
    NavMeshArray* pNavMeshes;                                                                // 0x68
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;                   // 0x70
    void* spAutoWater;                                                                       // 0x88
    uint64_t waterSetUnk90;                                                                  // 0x90
    uint64_t waterSetUnk98;                                                                  // 0x98
    uint64_t waterSetUnkA0;                                                                  // 0xa0
    uint64_t waterSetUnkA8;                                                                  // 0xa8
    uint64_t waterSetUnkB0;                                                                  // 0xb0
    uint64_t waterSetUnkB8;                                                                  // 0xb8
    BSSpinLock kSpinLock;                                                                    // 0xc0
    TESWorldSpace* pWorldSpace;                                                              // 0xc8
    LOADED_CELL_DATA* pLoadedData;                                                           // 0xd0
    BGSLightingTemplate* pLightingTemplate;                                                  // 0xd8
    uint64_t hVisibilityData;                                                                // 0xe0
    unsigned int RootVisibilityCellID;                                                       // 0xe8
    unsigned short usVisCalcDate;                                                            // 0xec
    unsigned short usPreCombineDate;                                                         // 0xee
};

// src: PC_PDB_2019 0x140f03a20
void ProcessLists::ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeLevel, bool abForceLastSeenTime)
{
    bool bStartOver = false;
    do
    {
        ChangeProcessLevelFunctor func(abChangeLevel, abForceLastSeenTime);
        apCell->ForEachReference(func);
        bStartOver = func.QStartOver();
        for (unsigned int i = 0; i < func.ActorForTempchange.size; ++i)
        {
            GetSingleton()->AddActorToTempChangeList(func.ActorForTempchange[i]);
        }
    } while (bStartOver);
}
}   // namespace ns_ProcessLists_ChangeProcessLevel
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f03ba0  game/ai/ProcessLists.cpp:2500
namespace ns_ProcessLists_ProcessActorsAnimationPose {


namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1404996a0 (one instantiation of this template)
    template <class Func>
    BSContainer::ForEachResult ForEachReference(const Func& func)
    {
        BSAutoLock<BSSpinLock> guard(spinLock);
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (int32_t i = static_cast<int32_t>(referenceCount.size) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
            NiPointer<TESObjectREFR>* refs = static_cast<NiPointer<TESObjectREFR>*>(references.data);
            result = func(refs[static_cast<uint32_t>(i)]);
        }
        return result;
    }

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spExtraList_pPtr;
    uint64_t pCellDataInterior;
    uint64_t pCellLand;
    uint64_t unk60;
    uint64_t pNavMeshes;
    BSTArrayHeapAllocator references;     // src: reasoned name
    BSTArrayBase referenceCount;          // src: reasoned name
    uint32_t unk84;
    uint64_t spAutoWater_pPtr;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkB0;
    uint64_t WaterSet_pTable;
    BSSpinLock spinLock;                  // src: reasoned name
};

// Resets the animation pose of each actor of a cell.  src: reasoned name
struct ActorAnimationPose_ProcessActorsAnimationPoseFunctor_operator_call {
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& ref) const;  // 0x140f19450
};

class ProcessLists {
public:
    void ProcessActorsAnimationPose(TESObjectCELL* cell);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t HighActorHandleArray_pBuffer;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t LowActorHandleArray_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t MiddleHighActorHandleArray_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t MiddleLowActorHandleArray_pBuffer;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t GlobalTempEffectA_pBuffer;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t MagicEffectA_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t InterfaceEffectA_pBuffer;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ReferenceMuzzleFlashList_m_item;
    uint64_t ReferenceMuzzleFlashList_m_pkNext;
    uint64_t TempShouldMoveArray_pBuffer;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t AliveActorList_m_pkNext;
    uint64_t unk190;
    uint64_t IdleChatterActorList_m_pkNext;
    uint64_t unk1A0;
    uint64_t RandomDialogueActorList_m_pkNext;
    uint64_t InitPackageLocationsQueue_pBuffer;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t InitAnimPositionQueue_pBuffer;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t SyncPositionQueue_pBuffer;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t iCurrentMiddleLowActor;
    uint16_t unk214;
    uint8_t bRunAnimations;
    bool processingAnimationPose;         // src: reasoned name
};

// src: PC_PDB_2019 0x140f03ba0
void ProcessLists::ProcessActorsAnimationPose(TESObjectCELL* apCell)
{
    ActorAnimationPose_ProcessActorsAnimationPoseFunctor_operator_call procActorAnimPoseFunct;
    apCell->ForEachReference(procActorAnimPoseFunct);
    processingAnimationPose = false;
}
}   // namespace ns_ProcessLists_ProcessActorsAnimationPose

// @f4 0x140f03c70  game/ai/ProcessLists.cpp:2833
namespace ns_ProcessLists_ChangeProcessLevelTempList {

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};




// src: PC_PDB_2019 (TESForm); only what this function uses
class TESFileArray;


class PlayerCharacter
{
public:
    bool IsSleepingorResting();
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type. This form clears a stale handle.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
                ahHandle.uiHandle = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& ahRef);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(BSTArray& arArray, unsigned int auiIndex)
            : pEntry(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + auiIndex) {}
        ~iterator() {}

        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                pEntry = arOther.pEntry;
            return *this;
        }
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    iterator RemoveAt(const iterator& aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
                it = RemoveAt(it);
            else
                ++it;
        }
    }
};


// A list of items kept in fixed-size pages.  src: PC_PDB_2019 (class name); field names are guesses
template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[PageCount];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apEntry, Page* apPage) : pEntry(apEntry), pPage(apPage) {}

        T& operator*() const { return *pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            if (pEntry >= pPage->Items + PageCount)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Items;
            }
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pAddPos(0), pHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    iterator end()
    {
        T* pPos = pAddPos;
        if (pCurr && pPos >= pCurr->Items + PageCount && pCurr->pNext)
            pPos = pCurr->pNext->Items;
        return iterator(pPos, 0);
    }
    iterator begin()
    {
        return pHeadPos == pAddPos ? end() : iterator(pHead ? pHeadPos : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pAddPos;
    T* pHeadPos;
    unsigned int uiSize;
};

// The thread's memory context.
extern __declspec(thread) unsigned int etMemContextS;

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern BSSpinLock TempChangeListLock;          // TempChangeListLock
extern PlayerCharacter* pPlayer_2;    // the player

class ProcessLists;
typedef BSTObjectArena<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> RefHandleArena;

struct lambda_af77669a1150b59012f88097e8934466;

// The lambda's operator(), compiled by the game as its own function; called with the closure first.
BSContainer::ForEachResult ProcessLists_lambda_af77669a_operator_call(const lambda_af77669a1150b59012f88097e8934466* apClosure, BSPointerHandle<TESObjectREFR>& ahItem, bool& abShouldDelete);

// The test run on each queued reference.  src: PC_PDB_2019 (lambda in ChangeProcessLevelTempList)
struct lambda_af77669a1150b59012f88097e8934466
{
    ProcessLists* pThis;
    RefHandleArena* pRefsToDeferDeleteA;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahItem, bool& abShouldDelete) const
    {
        return ProcessLists_lambda_af77669a_operator_call(this, ahItem, abShouldDelete);
    }
};




// src: PC_PDB_2019 (ProcessLists, 536 bytes); members past TempShouldMoveArray are left out
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ChangeProcessLevelTempList();

    BSSemaphore MovementSyncSema;                                       // +010
    float fCrimeUpdateTimer;                                            // +018
    float fRemoveExcessDeadTimer;                                       // +01C
    int iNumberHighActors;                                              // +020
    int iNumberFullyEnabledHighActors;                                  // +024
    int iCrimeNumber;                                                   // +028
    BSPointerHandle<Actor> hStatdetect;                                 // +02C
    bool bRunDetection;                                                 // +030
    bool bShowDetectionStats;                                           // +031
    bool bProcessHigh;                                                  // +032
    bool bProcessLow;                                                   // +033
    bool bProcessMHigh;                                                 // +034
    bool bProcessMLow;                                                  // +035
    bool bProcessSche;                                                  // +036
    bool bShowSubtitle;                                                 // +037
    bool bUpdatingLowList;                                              // +038
    float fSecondsPassedNoProcess;                                      // +03C
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;             // +040
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;              // +058
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;       // +070
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;        // +088
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];             // +0A0
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                      // +0C0
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;               // +0F8
    BSSpinLock GlobalEffectsLock;                                       // +110
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;                    // +118
    BSSpinLock MagicEffectsLock;                                        // +130
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;                // +138
    BSSpinLock InterfaceEffectsLock;                                    // +150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;                // +158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;      // +168
};

// src: PC_PDB_2019 0x140f03c70
void ProcessLists::ChangeProcessLevelTempList()
{
    BSAutoLock<BSSpinLock> kLock(TempChangeListLock);
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x70), false, 0, 0);
    if (!pPlayer_2->IsSleepingorResting())
    {
        RefHandleArena refsToDeferDeleteA;
        lambda_af77669a1150b59012f88097e8934466 kTest = { this, &refsToDeferDeleteA };
        TempShouldMoveArray.ConditionalRemove(kTest, false);

        for (RefHandleArena::iterator it = refsToDeferDeleteA.begin(), e = refsToDeferDeleteA.end(); it != e; ++it)
        {
            BSPointerHandle<TESObjectREFR> href = *it;
            DeferredDeleter::Add(href);
        }

        BSTArray<BSPointerHandle<TESObjectREFR> >& kArray = TempShouldMoveArray;
        BSTArray<BSPointerHandle<TESObjectREFR> >::iterator it(0);
        it = kArray.begin();
        for (BSTArray<BSPointerHandle<TESObjectREFR> >::iterator e = kArray.end(); it != e; ++it)
        {
            BSPointerHandle<TESObjectREFR> hitem = *it;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hitem, spref);
            if (spref)
                spref->SetNeedToChangeProcess(true);
        }
    }
}
}   // namespace ns_ProcessLists_ChangeProcessLevelTempList

// @f4 0x140f04000  game/ai/ProcessLists.cpp:2794
namespace ns_ProcessLists_UpdateFollowerTempList {
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short formInfo;
  unsigned char formType;
  char formState[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

class TESPackage {
public:
    char packageData[0x24];
    unsigned char packType;
};

class Actor : public TESObjectREFR {
public:
    char referenceData[0x2d0 - 0x30];
    unsigned actorFlags;
    char actorData[0x300 - 0x2d4];
    AIProcess *currentProcess;
    RefHandle GetCurrentPackageTarget();
};
inline Actor *TESObjectREFR::AsActor() {
    return formType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class ProcessLists {
public:
    char processLists[0x168];
    BSTArray<RefHandle> TempShouldMoveArray;
    void UpdateFollowerTempList();
};
extern TESObjectREFR *pPlayer_2;
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern void AIProcess_CreateFollowforEscort(AIProcess *self, Actor *apActor, TESPackage *apEscort);
extern float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage *self, Actor *apMobileObject, bool);
extern void Actor_AddFollower(Actor *self, Actor *apFollower, float afIntendedDistance);

inline bool IsBitSet(unsigned flags, unsigned bit) {
    return ((flags >> bit) & 1) != 0;
}

struct ResolvedRef : NiPointer<TESObjectREFR> {
    explicit ResolvedRef(const RefHandle &h) { RefManager::GetSmartPointer(h, *this); }
};
// src: PC_PDB_2019 0x140f04000
void ProcessLists::UpdateFollowerTempList() {
    for (RefHandle hactor : TempShouldMoveArray) {
        NiPointer<TESObjectREFR> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        if (!spactor.ptr)
            continue;
        Actor *actor = spactor.ptr->AsActor();
        if (!actor || IsBitSet(actor->actorFlags, 9) || IsBitSet(actor->flags, 21) ||
            !IsBitSet(actor->actorFlags, 1) || !actor->currentProcess ||
            !AIProcess_GetPackageThatIsRunning_2(actor->currentProcess))
            continue;
        ResolvedRef sptarget(actor->GetCurrentPackageTarget());
        TESPackage *package = AIProcess_GetPackageThatIsRunning_2(actor->currentProcess);
        if (sptarget.ptr && package) {
            if (package->packType == 2) {
                if (sptarget.ptr->AsActor())
                    AIProcess_CreateFollowforEscort(actor->currentProcess, actor, package);
            } else if (sptarget.ptr != pPlayer_2) {
                if (Actor *follower = sptarget.ptr->AsActor())
                    Actor_AddFollower(actor, follower, TESPackage_GetPackageRadiusActorToRefTarget(package, follower, false));
            }
        }
    }
}
}   // namespace ns_ProcessLists_UpdateFollowerTempList

// @f4 0x140f041e0  game/ai/ProcessLists.cpp:2302
namespace ns_ProcessLists_UpdateProcessLists {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};
class Actor;
class TESObjectREFR;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    RefrHandle;
class WriteGuard {
  BSReadWriteLock *lock;

public:
  WriteGuard(BSReadWriteLock *p) : lock(p) { lock->LockForWrite(); }
  WriteGuard(WriteGuard &&other) : lock(other.lock) { other.lock = 0; }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
class ExtraFollower {
public:
  struct FollowerInfo {
    ActorHandle hActor;
    float fIntendedFollowDistance;
  };
  char extraHeader[0x18];
  BSTArray<FollowerInfo> ActorFollowerArray;
};
class ExtraDataList {
public:
  char extraData[0x20];
  BSReadWriteLock lock;
  ExtraFollower *GetFollowerExtra();
  void RemoveFollowerExtra();
  WriteGuard LockForWrite() { return WriteGuard(&lock); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xd0];
  ExtraDataList *extraList;
  ExtraDataList *GetExtraDataList() const { return extraList; }
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - 0x108];
    AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {
public:
    RefrHandle GetRecentActionObject() const;
};
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern PlayerCharacter *pPlayer_2;
extern int Main_iSceneIsComplex;
extern unsigned hPlayer_2;
extern float appTimer_fDelta, fSystemTimeClock, AIProcess_fCurrentGameHour;
extern unsigned AIProcess_iCurrentGameYear;
extern int AIProcess_eCurrentGameMonth;
extern unsigned char AIProcess_cCurrentGameDay;
extern float fProcessListsUpdateHighFrameRate_uValue_str, fProcessListsUpdateTimeMax_uValue_str, fProcessListsUpdateLowFrameRate_uValue_str, fProcessListsUpdateTimeMin_uValue_str;
extern long LowListIndex_Active;
extern void *LowListIndex_EndEvent;
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
class LowListIndex {
public:
    LowListIndex(float, float, bool, float, unsigned);
    ~LowListIndex() {
        _InterlockedDecrement(&LowListIndex_Active);
        SetEvent(LowListIndex_EndEvent);
    }
};
class ProcessLists {
    char listState[0x18];
    float fCrimeUpdateTimer;
    char highProcessData[0x58 - 0x1c];
    BSTArray<ActorHandle> LowActorHandleArray;
    char processQueues[0x200 - 0x70];
    float fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer;
    unsigned iCurrentLowActor, iCurrentMiddleHighActor, iCurrentMiddleLowActor;
    bool bRunSchedules;
public:
    void UpdateProcessLists();
};
extern float Calendar_GetHour(Calendar const *self);
extern unsigned int Calendar_GetYear(Calendar const *self);
extern int Calendar_GetMonth(Calendar const *self);
extern int Calendar_GetDay(Calendar const *self);
extern int PlayerCharacter_GetRecentAction(PlayerCharacter const *self);
extern void CommentOnPlayerAction(int eAction, class TESObjectREFR * apObject, float & fPlayerActionCommentTimer, float fPlayerKnockObjectCommentTimer);
extern void BSDoorHavokController_ReenableDoors();
extern void ExtraFollower_RemoveNonFollowers(ExtraFollower *self, class Actor & arLeader);

extern int Actor_GetCurrentProcessType(Actor const *self);
extern void AIProcess_SetLastTimeProcessed(AIProcess *self, float afTime, bool aAffectMovement);
extern void ProcessLists_UpdateMiddleHighList(ProcessLists *self, bool abCheckTime);
extern void ProcessLists_DoUpdateLowList(ProcessLists *self, bool abCheckTime);
extern void ProcessLists_UpdateTheCrimeList(ProcessLists *self);

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
struct RecentReference : NiPointer<TESObjectREFR> {
    explicit RecentReference(const RefrHandle &handle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
    }
};

// src: PC_PDB_2019 0x140f041e0
void ProcessLists::UpdateProcessLists() {
    MemoryContext context(0x70);
    if (!bRunSchedules) return;
    AIProcess_fCurrentGameHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_iCurrentGameYear = Calendar_GetYear(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_eCurrentGameMonth = Calendar_GetMonth(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_cCurrentGameDay = static_cast<unsigned char>(Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
    if (fPlayerActionCommentTimer >= 0) fPlayerActionCommentTimer -= appTimer_fDelta;
    if (fPlayerKnockObjectCommentTimer >= 0) fPlayerKnockObjectCommentTimer -= appTimer_fDelta;
    if (!Main_iSceneIsComplex) {
        RecentReference sprecent(pPlayer_2->GetRecentActionObject());
        if (sprecent.ptr)
            CommentOnPlayerAction(PlayerCharacter_GetRecentAction(pPlayer_2), sprecent.ptr, fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer);
    }
    BSDoorHavokController_ReenableDoors();
    const float delta = appTimer_fDelta;
    fSystemTimeClock += delta;
    if (fSystemTimeClock > 100000.0f) fSystemTimeClock = 0;
    if (_isnan(fSystemTimeClock) || !_finite(fSystemTimeClock)) fSystemTimeClock = 0;
    {
        WriteGuard guard = pPlayer_2->extraList->LockForWrite();
        ExtraFollower *followers = pPlayer_2->GetExtraDataList()->GetFollowerExtra();
        if (followers) {
            ExtraFollower_RemoveNonFollowers(followers, *pPlayer_2);
            if (!followers->ActorFollowerArray.size) pPlayer_2->extraList->RemoveFollowerExtra();
            else {
                for (const auto &info : followers->ActorFollowerArray) {
                    if (info.hActor.value == hPlayer_2) continue;
                    NiPointer<Actor> sptarget;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(info.hActor, sptarget);
                    if (sptarget.ptr && sptarget.ptr->currentProcess && Actor_GetCurrentProcessType(sptarget.ptr) != 0) {
                        AIProcess *process = sptarget.ptr->currentProcess;
                        AIProcess_SetLastTimeProcessed(process, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - 1.0f, true);
                    }
                }
            }
        }
    }
    if (!Main_iSceneIsComplex) {
        float fps = delta > 0 ? 1.0f / delta : 0;
        float time = fProcessListsUpdateTimeMax_uValue_str;
        if (!(fps >= fProcessListsUpdateHighFrameRate_uValue_str)) {
            if (!(fps >= fProcessListsUpdateLowFrameRate_uValue_str)) time = fProcessListsUpdateTimeMin_uValue_str;
            else time = (fps / (fProcessListsUpdateLowFrameRate_uValue_str + fProcessListsUpdateHighFrameRate_uValue_str)) * (fProcessListsUpdateTimeMin_uValue_str + time);
        }
        unsigned actorCount = LowActorHandleArray.size;
        LowListIndex Indexer(time, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar), false, 0, actorCount);
        ProcessLists_UpdateMiddleHighList(this, true);
        ProcessLists_DoUpdateLowList(this, true);
        fCrimeUpdateTimer -= delta;
        if (!(fCrimeUpdateTimer > 0)) ProcessLists_UpdateTheCrimeList(this);
    }
}
}   // namespace ns_ProcessLists_UpdateProcessLists

// @f4 0x140f04650  game/ai/ProcessLists.cpp:950
namespace ns_ProcessLists_RemoveStaleHandles {
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

inline bool IsHandleValid(ActorHandle aHandle) {
  const unsigned iIndex = aHandle.iBits & 0x1fffff;
  const HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
  if (!(rEntry.iHandleEntryBits & 0x4000000) ||
      (rEntry.iHandleEntryBits & 0x3e00000) != (aHandle.iBits & 0x3e00000))
    return false;
  return (rEntry.pObject->m_uiRefCount >> 11) == iIndex;
}

enum VisitAction { Stop, Continue };

struct RemoveStaleHandle {
  VisitAction operator()(const ActorHandle &handle, bool &remove) const {
    remove = !IsHandleValid(handle);
    return Continue;
  }
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

// The process lists erase a stale handle by moving the last handle into its slot.
template <class T> class ProcessArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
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

  void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1) {
    uint32_t uiRemain = size - auiIndex - auiCount;
    uint32_t uiMove = uiRemain < auiCount ? uiRemain : auiCount;
    MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
    size -= auiCount;
  }

  iterator erase(const iterator &aIter) {
    uint32_t uiIndex = static_cast<uint32_t>(aIter.current - static_cast<T *>(data));
    RemoveFast(uiIndex);
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(data) + uiIndex);
  }

  template <class Visitor> __forceinline void ConditionalRemove(const Visitor &visit) {
    iterator it = begin();
    VisitAction action = Continue;
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it, remove);
      if (remove)
        it = erase(it);
      else
        ++it;
    }
  }
};

extern BSSpinLock ProcessArraysLock;

class ProcessLists {
public:
  unsigned char processState[0x40];
  ProcessArray<ActorHandle> HighActorHandleArray;
  ProcessArray<ActorHandle> LowActorHandleArray;
  ProcessArray<ActorHandle> MiddleHighActorHandleArray;
  ProcessArray<ActorHandle> MiddleLowActorHandleArray;
  ProcessArray<ActorHandle> *AllProcessArrays[4];
  void RemoveStaleHandles();
};

// src: PC_PDB_2019 0x140f04650
void ProcessLists::RemoveStaleHandles() {
  BSAutoLock<BSSpinLock> locker(ProcessArraysLock);
  for (ProcessArray<ActorHandle> *pArray : AllProcessArrays) {
    if (pArray)
      pArray->ConditionalRemove(RemoveStaleHandle());
  }
}
}   // namespace ns_ProcessLists_RemoveStaleHandles

// @f4 0x140f04810  game/ai/ProcessLists.cpp:970
namespace ns_ProcessLists_LowMovementMessages {
class Actor;
class MovementControllerNPC
{
public:
    void ProcessMessages();
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESFile;
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};


// A handle table entry. The type and member names are guesses.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSTLocklessQueue
{
    template <class T, int Count, int Tag> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<ActorHandle, 2048, 0> MovementMessageQueue_Queued_QueueA_0;
extern BSTLocklessQueue::PtrMultiProdCons<ActorHandle, 2048, 0> MovementMessageQueue_Free_QueueA_0;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void LowMovementMessages();
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];  // Seven list pointers in the original layout.
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;
    BSSimpleList<ActorHandle> AliveActorList;
    BSSimpleList<ActorHandle> IdleChatterActorList;
    BSSimpleList<ActorHandle> RandomDialogueActorList;
    BSTArray<ActorHandle> InitPackageLocationsQueue;
    BSSpinLock PackageLocationsQueueLock;
    BSTArray<ActorHandle> InitAnimPositionQueue;
    BSTArray<BSTSmartPointer<SyncQueueObj> > SyncPositionQueue;
    float fPlayerActionCommentTimer;
    float fPlayerKnockObjectCommentTimer;
    unsigned int iCurrentLowActor;
    unsigned int iCurrentMiddleHighActor;
    unsigned int iCurrentMiddleLowActor;
    bool bRunSchedules;
};

static_assert(offsetof(ProcessLists, bRunSchedules) == 0x214, "schedule flag offset");

// src: PC_PDB_2019 0x140f04810
void ProcessLists::LowMovementMessages()
{
    if (bRunSchedules)
    {
        while (ActorHandle* handle = MovementMessageQueue_Queued_QueueA_0.Next())
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(*handle, spactor);
            if (spactor && spactor->QMovementControllerNPC().pPtr)
                spactor->QMovementControllerNPC().pPtr->ProcessMessages();
            *handle = BSUntypedPointerHandle_21_5_hNull;
            MovementMessageQueue_Free_QueueA_0.Add(handle);
        }
    }
}
}   // namespace ns_ProcessLists_LowMovementMessages

// @f4 0x140f05460  game/ai/ProcessLists.cpp:2075
namespace ns_ProcessLists_SkipHighListFadeIn {
// src: PC_PDB_2019 0x140f05460
// Walks HighActorHandleArray and skips fade-in on each actor's AI process.


class TESForm {
public:
	virtual ~TESForm();
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

class Actor;

class AIProcess {
public:
	void SkipFadeIn(Actor* apActor);
};

class Actor : public TESObjectREFR {
public:
	char _pad_actor[0x300 - 0x30];
	AIProcess* pCurrentProcess;
};

static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess");

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	BSTArrayIterator<T> end()
	{
		T* last;
		if (!size) {
			last = 0;
		} else {
			last = static_cast<T*>(data) + size;
		}
		return BSTArrayIterator<T>(last);
	}
};

class ProcessLists {
public:
	char _pad[0x40];
	BSTArray<unsigned int> HighActorHandleArray;

	void SkipHighListFadeIn();
};

static_assert(offsetof(ProcessLists, HighActorHandleArray) == 0x40, "HighActorHandleArray");

void ProcessLists::SkipHighListFadeIn()
{
	for (unsigned int& bits : HighActorHandleArray) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			pActor->pCurrentProcess->SkipFadeIn(pActor);

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace ns_ProcessLists_SkipHighListFadeIn

// @f4 0x140f05580  game/ai/ProcessLists.cpp:3432
namespace ns_ProcessLists_InitPackageLocations {
class Actor;
class TESObjectREFR;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = nullptr;
        }
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    int Find(const T& item) {
        int index = -1;
        const unsigned numItems = size;
        for (unsigned i = 0; i < numItems && index == -1; ++i) {
            if ((*this)[i].iBits == item.iBits) index = i;
        }
        return index;
    }
    void RemoveFast(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned count = remaining < 1 ? remaining : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&);
};
class ActorValue {
public:
    char attributes[0xd8];
    ActorValueInfo* pHEALTH;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char eventSinks[0x58-0x30];
    ActorValueOwner actorValues;
    char referenceState[0xe0-0x60];
    TESBoundObject* pObjectReference;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300-0xe8];
    AIProcess* pCurrentProcess;
    ActorHandle GetActorHandle();
    void InitPackageLocations(bool);
    void SetLifeState(int state) {
        struct Dispatch {
            void (*preceding[261])();
            void (*SetLifeState)(Actor*, int);
        };
        (*reinterpret_cast<Dispatch* const*>(this))->SetLifeState(this, state);
    }
    bool HasUsableBase() const { return !IsBitSet(iFormFlags,5) && pObjectReference; }
    float Health() {
        const ActorValueInfo& health = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
        return actorValues.GetActorValue(health);
    }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern BSSpinLock ProcessArraysLock;
static __forceinline void LockProcessList(BSSpinLock& lock) {
    unsigned thread = GetCurrentThreadId();
    if (lock.owningThread == thread)
        _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned*>(&lock.lockCount)));
    else {
        unsigned attempts = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned*>(&lock.lockCount)),1,0) != 0) {
            if (attempts < 10000) { ++attempts; Sleep(0); }
            else Sleep(1);
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}
class ProcessLists {
public:
    char actorListState[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
    void InitPackageLocations();
    __forceinline void RemoveLowActor(const ActorHandle& handle) {
        LockProcessList(ProcessArraysLock);
        BSTArray<ActorHandle>* list = AllProcessArrays[3];
        int index = list->Find(handle);
        if (index != -1) AllProcessArrays[3]->RemoveFast(index);
        ProcessArraysLock.Unlock();
    }
};
enum CALENDAR_MONTH {};
class Calendar { public: unsigned GetYear() const; CALENDAR_MONTH GetMonth() const; };
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float AIProcess_fCurrentGameHour;
extern unsigned AIProcess_iCurrentGameYear;
extern int AIProcess_eCurrentGameMonth;
extern unsigned char AIProcess_cCurrentGameDay;
extern float Calendar_GetHour(const Calendar *);
extern unsigned char Calendar_GetDay(const Calendar *);

// src: PC_PDB_2019 0x140f05580
void ProcessLists::InitPackageLocations() {
    AIProcess_fCurrentGameHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    AIProcess_iCurrentGameYear = BSTSingletonSDMBase_pinstanceS_Calendar->GetYear();
    AIProcess_eCurrentGameMonth = BSTSingletonSDMBase_pinstanceS_Calendar->GetMonth();
    AIProcess_cCurrentGameDay = Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar);
    for (BSTArray<ActorHandle>* list : AllProcessArrays) {
        if (!list) continue;
        for (ActorHandle hactor : *list) {
            NiPointer<Actor> spactor;
            ActorManager::GetSmartPointer(hactor, spactor);
            if (spactor) {
                if (spactor->HasUsableBase() && spactor->Health() > 0.0f)
                    spactor->InitPackageLocations(false);
                else {
                    if (spactor->HasUsableBase() && !(spactor->Health() > 0.0f))
                        spactor->SetLifeState(2);
                    if (spactor->pCurrentProcess)
                        RemoveLowActor(spactor->GetActorHandle());
                }
            }
        }
    }
}
}   // namespace ns_ProcessLists_InitPackageLocations

// @f4 0x140f06020  game/ai/ProcessLists.cpp:3607
namespace ns_ProcessLists_ProcessInitAnimPositionQueue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}


struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct PendingQueue {
    void BSTArray_ConditionalRemove_lambda_2cd66446(void** item, bool clear);
};

struct ProcessLists {
    void ProcessLists_ProcessInitAnimPositionQueue();

    uint8_t unk00[0x1c8];
    BSSpinLock lock;
    PendingQueue queue;
};

// Clears the pending queue under the lock.
void ProcessLists::ProcessLists_ProcessInitAnimPositionQueue() {
    LockGuard guard(&lock);
    void* item;
    queue.BSTArray_ConditionalRemove_lambda_2cd66446(&item, true);
}
}   // namespace ns_ProcessLists_ProcessInitAnimPositionQueue

// @f4 0x140f06120  game/ai/ProcessLists.cpp:2751
namespace ns_ProcessLists_RebuildActorsCloseToPlayer {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: reasoned name (the actors near the player, kept in two buffers: the front one is read while the other is
// rebuilt)
namespace ActorRelativeToPlayer
{
    // src: PC_PDB_2019 0x140f12080
    void Add(Actor* apActor);
}

extern "C" uint32_t ActorRelativeToPlayer_uiFront;      // index of the front buffer of the actors near the player
extern "C" uint32_t ActorRelativeToPlayer_uiCount[2];   // number of actors in each buffer

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void RebuildActorsCloseToPlayer();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f06120
// Fills the back buffer of the actors near the player from the high process actors, then makes it the front one.
void ProcessLists::RebuildActorsCloseToPlayer()
{
    // Empty the back buffer.
    ActorRelativeToPlayer_uiCount[1 - ActorRelativeToPlayer_uiFront] = 0;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle and add it, even when it no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        ActorRelativeToPlayer::Add(spactor);
    }

    // Swap the buffers.
    _InterlockedExchange((long*)&ActorRelativeToPlayer_uiFront, 1 - ActorRelativeToPlayer_uiFront);
}
}   // namespace ns_ProcessLists_RebuildActorsCloseToPlayer

// @f4 0x140f06330  game/ai/ProcessLists.cpp:2736
namespace ns_ProcessLists_CalculateAliveActorList {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
    bool IsDead(bool abNotEssential) {
        typedef bool (*IsDeadFn)(Actor*, bool);
        return (*reinterpret_cast<IsDeadFn**>(this))[192](this, abNotEssential);
    }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> RefManager;


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(void* self, void* apDeallocateFn, void* apArg);

static inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

typedef BSSimpleList<ActorHandle> ActorList;

struct ActorListNode : ActorList {
    ActorListNode(ActorHandle item) { m_item = item; m_pkNext = 0; }
};

class ProcessLists {
    char processState[0x40];
    BSTArray<ActorHandle> HighActorHandleArray;
    char otherProcessLists[0x128];
    ActorList AliveActorList;
public:
    void CalculateAliveActorList();
};

// src: PC_PDB_2019 0x140f06330
void ProcessLists::CalculateAliveActorList() {
    while (AliveActorList.m_pkNext) {
        ActorList* next = AliveActorList.m_pkNext->m_pkNext;
        AliveActorList.m_pkNext->m_pkNext = 0;
        ActorList* node = AliveActorList.m_pkNext;
        if (node) {
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(node, 0, 0);
            GetMemoryManager()->Deallocate(node, false);
        }
        AliveActorList.m_pkNext = next;
    }
    AliveActorList.m_item.value = 0;
    for (ActorHandle hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        Actor* actor = spactor.ptr;
        if (actor && !actor->IsDead(false) && hactor.value) {
            ActorHandle item = hactor;
            if (AliveActorList.m_item.value) {
                ActorList* node = new (GetMemoryManager()->Allocate(sizeof(ActorList), 0, false))
                    ActorListNode(AliveActorList.m_item);
                node->m_pkNext = AliveActorList.m_pkNext;
                AliveActorList.m_pkNext = node;
            }
            AliveActorList.m_item = item;
        }
    }
}
}   // namespace ns_ProcessLists_CalculateAliveActorList

// @f4 0x140f067b0  game/ai/ProcessLists.cpp:2686
namespace ns_ProcessLists_PopRandomDialogueActorList {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};






// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* apMemory, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    // src: reasoned name (the heap, set up on first use)
    static MemoryManager& GetHeap();
};

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up

inline MemoryManager& MemoryManager::GetHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

typedef BSSimpleList<BSPointerHandle<Actor> > ActorHandleList;

// src: PC_PDB_2019 0x140f1b910 (BSSimpleList<BSPointerHandle<Actor> >::RemoveAll)
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(ActorHandleList* apList, void (*apFunc)(ActorHandleList*, void*), void* apData);

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void PopRandomDialogueActorList();

    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // 58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // 70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // 88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // a0
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                  // c0
    BSTArray<BSTempEffect*> GlobalTempEffectA;                      // f8  NiPointer<BSTempEffect> elements
    BSSpinLock GlobalEffectsLock;                                   // 110
    BSTArray<BSTempEffect*> MagicEffectA;                           // 118
    BSSpinLock MagicEffectsLock;                                    // 130
    BSTArray<BSTempEffect*> InterfaceEffectA;                       // 138
    BSSpinLock InterfaceEffectsLock;                                // 150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;            // 158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;  // 168
    ActorHandleList AliveActorList;                                 // 180
    ActorHandleList IdleChatterActorList;                           // 190
    ActorHandleList RandomDialogueActorList;                        // 1a0
};

// src: PC_PDB_2019 0x140f067b0
// Lets the actor at the head of the random dialogue list speak and takes it off the list.
void ProcessLists::PopRandomDialogueActorList()
{
    // Q14: the list is reached through a local pointer; naming the member directly in each statement makes the
    // compiler recompute its address and gives 266 bytes instead of 235.
    ActorHandleList* pList = &RandomDialogueActorList;
    if (pList->m_pkNext || pList->m_item.m_handle.m_handle)
    {
        // Look the actor up and let it say its random dialogue when it has a process.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer reloads the pointer from the stack and gives other registers their roles.
        BSScopedHandleRef<Actor> spmember(LookupActorByHandle(pList->m_item));
        if (spmember && spmember->pCurrentProcess)
            spmember->pCurrentProcess->SendRandomDialogue(spmember);

        // Remove the head: the second node moves into the head and is freed.
        ActorHandleList* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_RemoveAll(pNext, 0, 0);
            MemoryManager::GetHeap().Deallocate(pNext, false);
        }
        else
        {
            pList->m_item.m_handle.m_handle = 0;
        }
    }
}
}   // namespace ns_ProcessLists_PopRandomDialogueActorList

// @f4 0x140f069f0  game/ai/ProcessLists.cpp:2994
namespace ns_ProcessLists_GetActorTargetinganObject {
class Actor;
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    uint32_t iBits;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}

    NiPointer<T> get() const;
};



// GetSmartPointer only reads the handle and writes the smart pointer it is given.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arSmartPointer);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arSmartPointer);
};

// Resolves the handle into a smart pointer (null when the handle is stale).
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* pSourceFiles;        // 08
    uint32_t uiFormFlags;      // 10
    uint32_t uiFormID;         // 14
    uint16_t usInGameFlags;    // 18
    uint8_t ucFormType;        // 1A
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class AIProcess
{
public:
    void ClearObjectFromAcquireList(uint32_t auiFormID);
    void RemoveHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;  // 300
};


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayAllocatorFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* pAllocator;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(!this->size ? 0 : static_cast<T*>(this->data));
    }
    iterator end()
    {
        return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    uint32_t Add(const T& aItem)
    {
        ScrapArrayAllocatorFunctor kFunctor;
        kFunctor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        kFunctor.pAllocator = this;
        const uint32_t uiIndex = this->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->capacity, sizeof(T));
        kFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
        return uiIndex;
    }
};

typedef BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> ActorHandleArray;

class ProcessLists
{
public:
    void GetActorTargetinganObject(uint32_t aId, TESObjectREFR* apTarget, BSScrapArray<BSPointerHandle<Actor> >& arOutArray);

    char pad00[0xA0];
    ActorHandleArray* allProcesses[4];  // A0
};

// src: PC_PDB_2019 0x140f069f0
void ProcessLists::GetActorTargetinganObject(uint32_t aId, TESObjectREFR* apTarget, BSScrapArray<BSPointerHandle<Actor> >& arOutArray)
{
    TESObjectREFR* pTarget = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(aId));
    for (ActorHandleArray* pList : allProcesses) {
        if (pList) {
            for (BSPointerHandle<Actor> hactor : *pList) {
                NiPointer<Actor> spactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    AIProcess* pProcess = spactor->pCurrentProcess;
                    if (pProcess) {
                        pProcess->ClearObjectFromAcquireList(aId);
                        if (pTarget) {
                            pProcess->RemoveHeadTrackTarget(spactor, pTarget);
                        }
                    }
                    NiPointer<TESObjectREFR> sptarget = spactor->GetCurrentTarget().get();
                    if (sptarget) {
                        if (sptarget->uiFormID == aId && apTarget != spactor) {
                            arOutArray.Add(hactor);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_ProcessLists_GetActorTargetinganObject

// @f4 0x140f06c10  game/ai/ProcessLists.cpp:3668
namespace ns_ProcessLists_IsActorTargetingREFinPackage {
// src: PC_PDB_2019 0x140f06c10 (function name, parameters and the locals hactor and spactor; ProcessLists::AllProcessArrays at 0xa0)
// src: PDB 1.10.155 (PTYPE; TESPackage's type byte at 0x24)

enum PTYPE
{
};

// src: PDB 1.10.155 (TESPackage: TESForm then the package data, whose type byte sits at 0x24)
class TESPackage : public TESForm
{
public:
    unsigned int iPackFlags;   // 20
    char cPackType;            // 24
};



// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters, both overloads)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);   // Q14: noalias
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);   // Q14: noalias
};

// the process's package target handle, returned through the caller's slot (an AIProcess member, unnamed in the map)
extern "C" __declspec(noalias) const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* AIProcess_GetTarget(
    AIProcess* apProcess, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* ahOut);   // Q14: noalias

// src: PDB 1.10.155 (ProcessLists: AllProcessArrays at 0xa0; the size, 0x218)
class ProcessLists
{
public:
    bool IsActorTargetingREFinPackage(const TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh);

    uint8_t unknown000[0xa0];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];   // a0
    uint8_t unknown0c0[0x158];
};

typedef BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActorHandleArray;

class ActorHandleIterator : public BSTArrayIteratorBase
{
public:
    ActorHandleIterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* value) : current(value) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *current; }
    ActorHandleIterator& operator++() { ++current; return *this; }
    bool operator!=(const ActorHandleIterator& other) const { return current != other.current; }

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* current;
};

// BSTArray begin and end, inline in the game: a null pointer for an empty array
__forceinline ActorHandleIterator QBegin(ActorHandleArray& arArray)
{
    return ActorHandleIterator(!arArray.size ? 0 : static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(arArray.data));
}

__forceinline ActorHandleIterator QEnd(ActorHandleArray& arArray)
{
    return ActorHandleIterator(!arArray.size ? 0 : static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(arArray.data) + arArray.size);
}

// Actor::GetCurrentPackage (the kit's Actor has data members only)
extern "C" __declspec(noalias) TESPackage* Actor_GetCurrentPackage(const Actor* apActor);   // Q14: noalias

// the actor flag at bit 30 of the actor's flags (0x2d0)
static inline bool QActorFlag30(const Actor* apActor)
{
    return (*reinterpret_cast<const unsigned int*>(apActor->m_uFlags) >> 30) & 1;
}

static inline NiPointer<TESObjectREFR> QPackageTargetRef(AIProcess* apProcess)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhTarget = *AIProcess_GetTarget(apProcess, &hTarget);
    NiPointer<TESObjectREFR> spTarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rhTarget, spTarget);
    return spTarget;
}

bool ProcessLists::IsActorTargetingREFinPackage(const TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh)
{
    bool bResult = false;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
    hactor.iBits = 0;
    for (BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* pArray : AllProcessArrays)
    {
        if (pArray)
        {
            ActorHandleIterator pIter = QBegin(*pArray);
            const ActorHandleIterator pEnd = QEnd(*pArray);
            for (; pIter != pEnd; ++pIter)
            {
                {
                    NiPointer<Actor> spactor;
                    hactor = *pIter;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                    if (!spactor)
                        continue;
                    TESPackage* pPackage = Actor_GetCurrentPackage(spactor);
                    bResult = pPackage && (QActorFlag30(spactor) || apType != PTYPE_ALARM) &&
                              QPackageTargetRef(spactor->pCurrentProcess) == apActor && pPackage->cPackType == apType;
                    if (bResult)
                        break;
                }
            }
        }
        if (bOnlyHigh)
            break;
    }
    return bResult;
}
}   // namespace ns_ProcessLists_IsActorTargetingREFinPackage

// @f4 0x140f06e10  game/ai/ProcessLists.cpp:3258
namespace ns_ProcessLists_NullOutActorsPackage {
class Actor;
class AIProcess;
class ExtraDataList;
class PackageTarget;
class TESPackage;
class TESObjectREFR;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};


template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class TESPackage;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const;
    void SetPackageExtra(TESPackage* apPack, int aiIndex, ObjectRefHandle ahRef, bool abcomplete, bool abactivated, bool abDoneOnce);
};

class AIProcess {
public:
    void ClearRunOncePackage(Actor& arActor);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abFlag);

    char data00[0x20];
    TESPackage* pCurrentPackage;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:

    char data30[0x100 - 0x30];
    ExtraDataList* pExtraList;
    char data108[0x300 - 0x108];
    AIProcess* pCurrentProcess;
};

extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern int Actor_GetProcessLevel(const Actor* self);

struct GlobalFlags {
    char data00[0x360];
    uint32_t uiFlags;
};
extern GlobalFlags* pSaveLoadGame;

class ProcessLists {
public:
    void NullOutActorsPackage(TESPackage* apPackage);

    char data00[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f06e10
void ProcessLists::NullOutActorsPackage(TESPackage* apPackage)
{
    for (BSTArray<ActorHandle>* pArray : AllProcessArrays) {
        if (pArray) {
            for (ActorHandle hactor : *pArray) {
                NiPointer<Actor> spactor;
                ActorManager::GetSmartPointer(hactor, spactor);
                if (spactor && !IsBitSet(spactor->iFormFlags, 21)) {
                    AIProcess* pProcess = spactor->pCurrentProcess;
                    if (pProcess) {
                        TESPackage* pRunning = AIProcess_GetPackageThatIsRunning_2(pProcess);
                        TESPackage* pCurrent = pProcess->pCurrentPackage;
                        if (pRunning != pCurrent) {
                            int iLevel = Actor_GetProcessLevel(spactor);
                            if ((iLevel == 0 || iLevel == 1) && pRunning == apPackage)
                                pProcess->ClearRunOncePackage(*spactor);
                        }
                        if (pCurrent == apPackage) {
                            pProcess->ClearCurrentPackage(*spactor);
                            if (!IsBitSet(pSaveLoadGame->uiFlags, 1))
                                pProcess->CheckforNewPackage(spactor, true);
                        }
                    }
                    if (spactor->pExtraList->GetPackageExtra() == apPackage)
                        spactor->pExtraList->SetPackageExtra(0, 0, BSUntypedPointerHandle_21_5_hNull, false, false, false);
                }
            }
        }
    }
}
}   // namespace ns_ProcessLists_NullOutActorsPackage

// @f4 0x140f07000  game/ai/ProcessLists.cpp:6089
namespace ns_ProcessLists_IterateMobs {
// src: PC_PDB_2019 0x140f07000
// Walks one process-level actor-handle array and runs the operator on each loaded actor.


class TESForm {
public:
	virtual ~TESForm();
	char _pad8[8];
	unsigned int formFlags;
	char _pad14[0xc];
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {
};

static_assert(offsetof(TESForm, formFlags) == 0x10, "formFlags");
static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	__forceinline BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	__forceinline BSTArrayIterator<T> end()
	{
		T* last;
		if (!size) {
			last = 0;
		} else {
			last = static_cast<T*>(data) + size;
		}
		return BSTArrayIterator<T>(last);
	}
};

class MobIterOperator {
public:
	virtual ~MobIterOperator();
	virtual void Operate(Actor* apActor);

	int iProcessLevel;
};

class ProcessLists {
public:
	char _pad[0xa0];
	BSTArray<unsigned int>* AllProcessArrays[4];

	void IterateMobs(MobIterOperator& arIterOp);
};

static_assert(offsetof(ProcessLists, AllProcessArrays) == 0xa0, "AllProcessArrays");
static_assert(offsetof(MobIterOperator, iProcessLevel) == 0x8, "iProcessLevel");

void ProcessLists::IterateMobs(MobIterOperator& arIterOp)
{
	BSTArray<unsigned int>& arr = *AllProcessArrays[arIterOp.iProcessLevel];
	for (unsigned int& bits : arr) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			unsigned char stillLoading = static_cast<unsigned char>(pActor->formFlags >> 21);
			if ((stillLoading & 1) == 0) {
				arIterOp.Operate(pActor);
			}

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace ns_ProcessLists_IterateMobs

// @f4 0x140f07bb0  game/ai/ProcessLists.cpp:4874
namespace ns_ProcessLists_NullOutActorInCrimeList {
// src: PC_PDB_2019 0x140f07bb0

// Walks the seven global crime lists. A crime whose criminal or victim is the
// given reference is unlinked and deleted; otherwise the reference, when it is
// an actor, is dropped from the crime's know list and its pending reaction.

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* apHeap, int* apInitState) throw();

static inline void HeapFree(void* apMemory)
{
    MemoryManager* pheap = &MemoryManager_Instance_cbuffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(pheap, &MemoryManager_Instance_uiinitFence);
    pheap->Deallocate(apMemory, false);
}

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd((long*)&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm() throw();

    uint8_t GetFormType() const { return cFormType; }

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;                // +0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Crime;

class AIProcess
{
public:
    Crime* GetCrimeReaction() throw();
    void SetCrimeReaction(Crime* apCrime) throw();
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk030[0x2d0];
    AIProcess* currentProcess;        // +0x300
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};


struct HandleTableEntry
{
    uint32_t uiState;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();

    static __forceinline bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uihandle = ahHandle.uiHandle;
        if (uihandle) {
            uint32_t uiindex = uihandle & 0x1fffff;
            uint32_t uiage = uihandle & 0x3e00000;
            HandleTableEntry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
            aspObject = static_cast<T*>(rentry.pObject);
            if (!(rentry.uiState & 0x4000000) || (rentry.uiState & 0x3e00000) != uiage
                || (aspObject->uiRefCount >> 11) != uiindex)
                aspObject = 0;
        }
        return aspObject != 0;
    }
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (!(apActor->uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

class Crime
{
public:
    ~Crime() throw();
    static void operator delete(void* apMemory) { HeapFree(apMemory); }

    void RemoveActorKnowList(BSPointerHandle<Actor> ahActor) throw();

    uint64_t unk00;
    BSPointerHandle<Actor> hVictim;   // +0x08
    BSPointerHandle<Actor> hCriminal; // +0x0c
};

void BSSimpleList_Crime_dtor(BSSimpleList<Crime*>* apNode) throw();

static inline void DeleteNode(BSSimpleList<Crime*>* apNode)
{
    BSSimpleList_Crime_dtor(apNode);
    HeapFree(apNode);
}

static inline bool IsEmpty(const BSSimpleList<Crime*>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

// Drops the first node of the list by pulling the second one into it.
static __forceinline void RemoveHead(BSSimpleList<Crime*>* apList)
{
    BSSimpleList<Crime*>* pnext = apList->m_pkNext;
    if (pnext) {
        apList->m_pkNext = pnext->m_pkNext;
        apList->m_item = pnext->m_item;
        pnext->m_pkNext = 0;
        DeleteNode(pnext);
    } else {
        apList->m_item = 0;
    }
}

static __forceinline void Remove(BSSimpleList<Crime*>* apList, Crime* apItem)
{
    if (IsEmpty(apList))
        return;
    BSSimpleList<Crime*>* pnode = apList;
    BSSimpleList<Crime*>* pprev = apList;
    do {
        if (pnode->m_item == apItem) {
            if (pnode == apList) {
                RemoveHead(apList);
            } else {
                pprev->m_pkNext = pnode->m_pkNext;
                pnode->m_pkNext = 0;
                DeleteNode(pnode);
            }
            return;
        }
        pprev = pnode;
        pnode = pnode->m_pkNext;
    } while (pnode);
}



class ProcessLists : public BSTEventSink<PositionPlayerEvent>
{
public:
    void NullOutActorInCrimeList(TESObjectREFR* apRef);

    uint8_t SourceFiles_pArray[0xb8];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7]; // +0xc0
};

void ProcessLists::NullOutActorInCrimeList(TESObjectREFR* apRef)
{
    BSSimpleList<Crime*>** pit = GlobalCrimeListArray;
    BSSimpleList<Crime*>** pend = pit + 7;
    for (; pit != pend; ++pit) {
        BSSimpleList<Crime*>* pprev = 0;
        BSSimpleList<Crime*>* pnode = *pit;
        while (pnode) {
            if (IsEmpty(pnode))
                break;
            Crime* pcrime = pnode->m_item;
            if (pcrime) {
                NiPointer<Actor> spcriminal;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pcrime->hCriminal, spcriminal);
                NiPointer<Actor> spvictim;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pcrime->hVictim, spvictim);
                if (spcriminal == apRef || spvictim == apRef) {
                    if (pprev) {
                        Remove(pprev, pcrime);
                        pnode = pprev->m_pkNext;
                    } else {
                        RemoveHead(pnode);
                    }
                    delete pcrime;
                } else {
                    if (apRef) {
                        Actor* pactor = apRef->GetFormType() == 0x41 ? static_cast<Actor*>(apRef) : 0;
                        if (pactor) {
                            if (pactor->currentProcess && pactor->currentProcess->GetCrimeReaction() == pcrime)
                                pactor->currentProcess->SetCrimeReaction(0);
                            pcrime->RemoveActorKnowList(GetActorHandle(pactor));
                        }
                    }
                    pprev = pnode;
                    pnode = pnode->m_pkNext;
                }
            } else if (pprev) {
                pnode = pprev->m_pkNext;
            } else {
                RemoveHead(pnode);
            }
        }
    }
}
}   // namespace ns_ProcessLists_NullOutActorInCrimeList

// @f4 0x140f08030  game/ai/ProcessLists.cpp:3307
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ProcessLists_GetActorRefInHigh_TESNPC {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f08030 (function name, parameters and the locals)
// src: PDB 1.10.155 (classes, bases, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (static const member hNull of BSUntypedPointerHandle<21, 5>)
extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;


// src: PDB 1.10.155 (class, the members, GetDeleted; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    bool GetDeleted() const { return (iFormFlags >> 21) & 1; }

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;        // 1a
    uint8_t unknown01b[0x5];
};


class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class, the base; the size, 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};

// src: PDB 1.10.155 (class, the first base; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject
{
public:
    uint8_t unknown068[0x148];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x308)
class TESNPC : public TESActorBase
{
public:
    uint8_t unknown1b0[0x158];
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

class ExtraDataList;

// src: PDB 1.10.155 (class, the base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (struct, the member; the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 20
    uint8_t unknown028[0x8];
};

class BGSInventoryList;

// src: PDB 1.10.155 (class, the bases, the members, GetObjectReference and QExtra; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    ExtraDataList& QExtra() { return *spExtraList; }

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    LOADED_REF_DATA* pLoadedData;        // f0
    BGSInventoryList* pInventoryList;    // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry)
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PDB 1.10.155 (the base, the constructor with its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};



// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (class, the member at 0x40; the size, 0x218)
class ProcessLists
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESNPC* apNpc, bool __formal);

    uint8_t unknown000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 40
    uint8_t unknown058[0x1c0];
};

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetActorRefInHigh(TESNPC* apNpc, bool __formal)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > result = BSUntypedPointerHandle_21_5_hNull; // Q14: holds the null handle at entry and the matching handle once found, kept for the bytes (the PDB lists no such local)
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor.getPtr() && !spactor->GetDeleted() &&
            (apNpc == spactor->GetObjectReference() || spactor->QExtra().GetLevCreaOriginalBase() == apNpc))
        {
            result = hactor;
            break;
        }
    }
    return result;
}
}   // namespace ns_ProcessLists_GetActorRefInHigh_TESNPC
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f08340  game/ai/ProcessLists.cpp:3333
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ProcessLists_GetOwnerIfStealingIsCrime {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140f08340 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual slots
// of the stand-in types; template parameter names are ours; untouched ranges are gaps named by their offset)

class Actor;
class Crime;
class TESObjectREFR;
class ProcessLists;
class ExtraDataList;
class PlayerCharacter;
class TESActorBase;
class TESBoundObject;

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};


// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, the base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (struct, the member; the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 20
    uint8_t unknown028[0x8];
};

class BGSInventoryList;

// src: PDB 1.10.155 (the class template BSPointerHandle: base, the constructors and the assignments, with their
// parameters)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiBits) { this->iBits = aiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }

    bool IsBitwiseNull() const { return this->iBits == 0; }
    unsigned int QIndex() const { return this->iBits & 0x1fffff; }
    unsigned int QAge() const { return this->iBits & 0x3e00000; }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer for a non-const handle and its parameters); the body as the game's
// own copy of the Actor instance (0x140023740) has it: the handle's entry gives the object, kept only while the entry
// is in use, of the handle's age, and still names that entry, else the handle is cleared. The const-handle overload is
// declared only.
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut.getPtr()->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut.getPtr()->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a non-const handle and its parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class TESForm: the virtual destructor and slots, the members used and their offsets,
// GetDeleted and SetInGameFormFlags with their parameters; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    bool GetDeleted() const { return (iFormFlags >> 21) & 1; }
    void SetInGameFormFlags(unsigned short ausFlags, bool abBool);

private:
    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;

public:
    unsigned char cFormType;

private:
    uint8_t unknown01b[0x5];
};


// src: PDB 1.10.155 (class, the first base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t InitComponent[0x48];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};



// src: PDB 1.10.155 (namespace, enumeration, the enumerator used)
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_TYPE_STEAL = 0
    };
}

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum DIALOGUE_SUBTYPE
{
    DST_COMBAT_STEAL_NC = 0x37
};

// src: PDB 1.10.155 (enumeration)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NORMAL = 3
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end
// and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};



// src: PDB 1.10.155 (bases; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
public:
    uint8_t GetFormDetailedString[0xe0];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x308)
class TESNPC : public TESActorBase
{
public:
    uint8_t Copy[0x308 - 0x1b0];
};



// src: PDB 1.10.155 (class with its bases and the distance method with its parameters; its virtual slots 74 to 191
// by their offset, the Get3D overload pair in descending slot order, and IsDead at its slot; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    ExtraDataList& QExtra() { return *spExtraList; }

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();

    TESObjectCELL* pParentCell;                                          // b8
    OBJ_REFR data;                                                       // c0
    LOADED_REF_DATA* pLoadedData;                                        // f0
    BGSInventoryList* pInventoryList;                                    // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t QHasCurrents[0x8];
};

// src: PDB 1.10.155 (class with its first base, the IsDead override and the next virtual slots; the life-state bit-field word at 0x130 follows the shared actor-state layout; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool GetIgnoreCrime(PackageNS::CRIME_TYPE aCrimeType, Actor* apCriminal, TESObjectREFR* apTarget, unsigned int aiValue);
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aCrimeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE aeSubtype);

    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual float GetHeading() const;

    uint8_t GetObstacle[0x20];
    unsigned int nMoveMode : 14;       // 130
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    uint8_t unknown134[0x490 - 0x134];
};

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// a .data global with no name in the shared map: the invalid handle (hNull, src: PDB 1.10.155)
extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// a .data global with no name in the shared map: the process lists singleton's instance pointer (pinstanceS, src: PDB 1.10.155)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// a .rdata float with no name in the shared map: the object-weight detection multiplier setting's value (fObjectWeightPickupDetectionMult, src: PDB 1.10.155)
extern const float fObjectWeightPickupDetectionMult_uValue_str;

// src: PDB 1.10.155 (class with its members at their offsets and the accessors; the size, 0x88)
class Crime
{
public:
    unsigned int CalculateValueofStolenItem() const;
    PackageNS::CRIME_TYPE GetCrimeType() const { return ecrime; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCrimeTarget() const { return hCrimetarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCriminal() const { return hCriminal; }
    float QWeight() const { return fWeight; }

    uint8_t unknown000[0x4];
    PackageNS::CRIME_TYPE ecrime;                                        // 04
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCrimetarget;  // 08
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCriminal;    // 0c
    uint8_t InitializeDataComponent[0x70 - 0x10];
    float fWeight;                                                       // 70
    uint8_t unknown074[0x88 - 0x74];
};

// src: PDB 1.10.155 (class with its member at its offset; the size, 0x218)
class ProcessLists
{
public:
    uint8_t unknown000[0x40];                                            // 00
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 40
    uint8_t LoadEdit[0x218 - 0x58];

    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aiLOSCount);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetOwnerIfStealingIsCrime(TESFaction* apFaction, TESNPC* apNpc, Crime* apCrime, bool abPlayerCriminal);
};

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetOwnerIfStealingIsCrime(TESFaction* apFaction, TESNPC* apNpc, Crime* apCrime, bool abPlayerCriminal)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hresult = BSUntypedPointerHandle_21_5_hNull;  // Q14: the invalid handle held as the result, kept for the bytes (the PDB lists no such local)
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor.getPtr() && !spactor->GetDeleted())
        {
            if ((apNpc && (apNpc == spactor->GetObjectReference() || spactor->QExtra().GetLevCreaOriginalBase() == apNpc)) ||
                (apFaction && spactor->GetActorBase()->GetFactionRank(apFaction, spactor.getPtr() == pPlayer_2.getPtr()) > -1))
            {
            if (!spactor->IsDead(false) && spactor->nLifeState != 3)
            {
                float fWeight = apCrime->QWeight();
                if (fWeight > 0.0f)
                    fWeight *= fObjectWeightPickupDetectionMult_uValue_str;
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcriminal(apCrime->GetCriminal());
                unsigned int uiLOSCount = 0;
                if (!abPlayerCriminal)
                {
                    int iDetection = BSTSingletonSDMBase_pinstanceS_ProcessLists->RequestHighestDetectionLevelAgainstActor(pPlayer_2.getPtr(), uiLOSCount);
                    if (static_cast<float>(iDetection) + fWeight > 0.0f)
                    {
                        hresult = hactor;
                        break;
                    }
                }
                else
                {
                    int iDetectionLevel = spactor->RequestDetectionLevel(pPlayer_2.getPtr(), DETECTION_PRIORITY_NORMAL);
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcrim(apCrime->GetCriminal());
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(apCrime->GetCrimeTarget());
                    PackageNS::CRIME_TYPE eCrimeType = apCrime->GetCrimeType();
                    unsigned int uiValue = apCrime->CalculateValueofStolenItem();
                    if (spactor->GetIgnoreCrime(eCrimeType, spcrim.getPtr(), sptarget.getPtr(), uiValue))
                    {
                        if (iDetectionLevel > 0)
                            spactor->SayCrimeDialogue(apCrime->GetCrimeType(), spcrim.getPtr(), sptarget.getPtr(), DST_COMBAT_STEAL_NC);
                    }
                    else if (static_cast<float>(iDetectionLevel) + fWeight > 0.0f)
                    {
                        hresult = hactor;
                        break;
                    }
                }
            }
            }
        }
    }
    return hresult;
}
}   // namespace ns_ProcessLists_GetOwnerIfStealingIsCrime
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140f08750  game/ai/ProcessLists.cpp:5352
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ProcessLists_ReferDestructorNullOut {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Q14: User-defined copy constructor and assignment match the engine ABI (by-value handles pass through memory).
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

class Actor;
class AIProcess;
class CombatController;
class ExtraDataList;
class PackageTarget;
class ProcessLists;
class TESObjectREFR;
class TESPackage;

class TESForm
{
public:
    virtual ~TESForm();
    unsigned char unknown008[8];
    unsigned int iFormFlags;
    unsigned int unknown014[1];
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[5];
};

// BSPointerHandleManager entry layout matching engine handle lookup.
template<class HandleType> class BSPointerHandleManager;
template<> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Handle lookup interface; out-of-line bodies are kept at the noted addresses.
template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    // Lookup through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // Lookup through a mutable handle; clears stale handles.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template<class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};


class BSExtraData
{
public:
    unsigned char unknown000[0x24];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollower;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    unsigned char unknown000[0x18];
};

// scoped read lock over the extra list's lock: locks at once, unlocks when the pointer is set
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle);
    // the extra data of one type, looked up under the list's read lock
    BSExtraData* GetByType(unsigned char type)
    {
        BSAutoReadLock locker(readWriteLock);
        return extraDataList.GetExtraData(type);
    }
    unsigned char unknown000[8];
    BaseExtraList extraDataList;
    BSReadWriteLock readWriteLock;
};

class CombatController
{
public:
    void RemoveTarget(Actor* target);
};

class AIProcess
{
public:
    void SetGreetingFlag(bool flag);
    void ClearMovementStopped();
    void ClearCurrentPackage(Actor& actor);
    void ClearRunOncePackage(Actor& actor);
    void ClearPathLookTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
    void ClearTarget();
    void ClearObjectFromAcquireList(TESObjectREFR* object);
    TESPackage* AIProcess_GetPackageThatIsRunning_2_();
    TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetIdleTarget_AIProcess_GetTarget();
};

class PackageTarget
{
    friend class ProcessLists;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};

class TESPackage
{
public:
    bool GetIsCreated() const;
    void SetPackageTarget(PackageTarget* target);
    TESObjectREFR* GetLocationReference(Actor* actor);
    void SetPackageLocation(const PackageLocation* location);
    unsigned char unknown000[0x40];
    // Q14: Inline accessor returning pTarget; preserves the live-range pressure of the caller.
    PackageTarget* GetPackageTarget() const { return pTarget; }
    PackageTarget* pTarget;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown030[0xd0];
    ExtraDataList* spExtraList;
    unsigned char unknown108[8];
};

class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknownVirtual110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknownVirtual308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknownVirtual330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void EndDialogue();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    TESPackage* GetPackageSetAsPcurrent();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    bool IsinDialogue();
    int Actor_GetProcessLevel_();
    TESPackage* GetCurrentPackage() const;
    void EndInterruptPackage(bool end);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR* target);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDialogueItemTarget() { return hDialogueItemTarget; }
    unsigned char unknown110[0x1f0];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x20];
    CombatController* pCombatController;
    unsigned char unknown330[0x4c];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
};


template<class T, class TAllocator> class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ProcessLists
{
public:
    unsigned char unknown000[0xa0];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];
    unsigned char unknown0c0[0xa8];
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> TempShouldMoveArray;
    void ReferDestructorNullOut(TESObjectREFR* apActor);
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern Actor* pPlayer_2;

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandleManager;

// src: PC_PDB_2019 0x140f08750
void ProcessLists::ReferDestructorNullOut(TESObjectREFR* apActor)
{
    Actor* pApActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hApActorHandle;
    hApActorHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
    pApActor = (apActor->cFormType == 0x41) ? static_cast<Actor*>(apActor) : nullptr;
    if (pApActor)
    {
        hApActorHandle = pApActor->GetActorHandle();
        if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pPlayer_2->GetDialogueItemTarget()) == apActor)
            pPlayer_2->hDialogueItemTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
    hReference.iBits = hApActorHandle.iBits;
    if (hApActorHandle.iBits == BSUntypedPointerHandle_21_5_hNull)
        hReference = apActor->GetHandle();

    bool bFirstProcessArray = true;
    for (auto* processArray : AllProcessArrays)
    {
        if (processArray)
        {
            for (auto hActor : *processArray)
            {
                AIProcess* pProcess;
                TESPackage* pRunningPackage;
                TESPackage* pSetPackage;
                BSExtraData* pExtra;
                bool bLoading;
                BSPointerHandleSmartPointer<ActorHandleManager> spactor(hActor);
                if (spactor)
                {
                bLoading = (spactor->iFormFlags >> 21) & 1;
                if (!bLoading)
                {
                pProcess = spactor->pCurrentProcess;
                if (BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetDialogueItemTarget()) == apActor)
                {
                    spactor->hDialogueItemTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
                    if (pProcess)
                    {
                        pProcess->SetGreetingFlag(false);
                        pProcess->ClearMovementStopped();
                    }
                }
                if (pProcess)
                {
                    pRunningPackage = spactor->pCurrentProcess->AIProcess_GetPackageThatIsRunning_2_();
                    pSetPackage = spactor->GetPackageSetAsPcurrent();
                    if (pRunningPackage && pRunningPackage->GetIsCreated())
                    {
                        if (pRunningPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pRunningPackage->GetPackageTarget()->GetTargReference()) == apActor))
                            pRunningPackage->SetPackageTarget(nullptr);
                        if (pRunningPackage->GetLocationReference(spactor) == apActor)
                            pRunningPackage->SetPackageLocation(nullptr);
                    }
                    if (pSetPackage && pSetPackage->GetIsCreated())
                    {
                        if (pSetPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pSetPackage->GetPackageTarget()->GetTargReference()) == apActor))
                            pSetPackage->SetPackageTarget(nullptr);
                        if (pSetPackage->GetLocationReference(spactor) == apActor)
                            pSetPackage->SetPackageLocation(nullptr);
                    }
                    if (bFirstProcessArray)
                    {
                        if ((BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetCurrentPackageTarget()) == apActor) ||
                            (pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_() && pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_()->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_()->GetPackageTarget()->GetTargReference()) == apActor)))
                        {
                            if (spactor->IsinDialogue())
                                spactor->EndDialogue();
                            else if (spactor->GetCurrentPackage() && spactor->GetCurrentPackage()->GetIsCreated())
                                spactor->EndInterruptPackage(false);
                            else
                            {
                                pProcess->ClearCurrentPackage(*spactor);
                                pProcess->ClearRunOncePackage(*spactor);
                            }
                        }
                    }
                    pProcess->ClearPathLookTarget(hReference);
                    pExtra = spactor->spExtraList->GetByType(0x19);

                    if (pExtra && (pExtra->hFollower.iBits == hReference.iBits))
                        pExtra->hFollower.iBits = BSUntypedPointerHandle_21_5_hNull;
                    if (spactor->pCombatController)
                        spactor->pCombatController->RemoveTarget(static_cast<Actor*>(apActor));
                    if (pApActor)
                        spactor->spExtraList->RemoveFollower(hApActorHandle);
                    if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetIdleTarget_AIProcess_GetTarget()) == apActor)
                        pProcess->ClearTarget();
                    if (BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetCurrentTarget()) == apActor)
                        spactor->SetCurrentTarget(nullptr);
                }
                }
                }
            }
        }
        bFirstProcessArray = false;
    }
    for (auto hitem : TempShouldMoveArray)
    {
        Actor* pActor;
        AIProcess* pProcess;
        TESPackage* pRunningPackage;
        TESPackage* pSetPackage;
        BSExtraData* pExtra;
        bool bLoading;
        BSPointerHandleSmartPointer<ReferenceHandleManager> spitem(hitem);
        if (spitem)
        {
        pActor = (spitem->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spitem)) : nullptr;
        if (pActor)
        {
        bLoading = (pActor->iFormFlags >> 21) & 1;
        if (!bLoading)
        {
        pProcess = pActor->pCurrentProcess;
        if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetDialogueItemTarget()) == apActor)
        {
            pActor->hDialogueItemTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
            if (pProcess)
            {
                pProcess->SetGreetingFlag(false);
                pProcess->ClearMovementStopped();
            }
        }
        if (pProcess)
        {
            pRunningPackage = pActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning_2_();
            pSetPackage = pActor->GetPackageSetAsPcurrent();
            if (pRunningPackage && pRunningPackage->GetIsCreated())
            {
                if (pRunningPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pRunningPackage->GetPackageTarget()->GetTargReference()) == apActor))
                    pRunningPackage->SetPackageTarget(nullptr);
                if (pRunningPackage->GetLocationReference(pActor) == apActor)
                    pRunningPackage->SetPackageLocation(nullptr);
            }
            if (pSetPackage && pSetPackage->GetIsCreated())
            {
                if (pSetPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pSetPackage->GetPackageTarget()->GetTargReference()) == apActor))
                    pSetPackage->SetPackageTarget(nullptr);
                if (pSetPackage->GetLocationReference(pActor) == apActor)
                    pSetPackage->SetPackageLocation(nullptr);
            }
            if (pActor->Actor_GetProcessLevel_() < 2)
            {
                if ((BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetCurrentPackageTarget()) == apActor) ||
                    (pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_() && pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_()->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2_()->GetPackageTarget()->GetTargReference()) == apActor)))
                {
                    if (pActor->IsinDialogue())
                        pActor->EndDialogue();
                    else if (pActor->GetCurrentPackage()->GetIsCreated())
                        pActor->EndInterruptPackage(false);
                    else
                    {
                        pProcess->ClearCurrentPackage(*pActor);
                        pProcess->ClearRunOncePackage(*pActor);
                    }
                }
            }
            pProcess->ClearObjectFromAcquireList(apActor);
            pExtra = pActor->spExtraList->GetByType(0x19);

            if (pExtra)
            {
                BSPointerHandleSmartPointer<ReferenceHandleManager> spextraTarget(pExtra->hFollower);
                if (spextraTarget == apActor)
                    pExtra->hFollower.iBits = BSUntypedPointerHandle_21_5_hNull;
            }
            if (pActor->pCombatController)
                pActor->pCombatController->RemoveTarget(static_cast<Actor*>(apActor));
            if (pApActor)
                pActor->spExtraList->RemoveFollower(hApActorHandle);
            if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetIdleTarget_AIProcess_GetTarget()) == apActor)
                pProcess->ClearTarget();
            if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetCurrentTarget()) == apActor)
                pActor->SetCurrentTarget(nullptr);
        }
        }
        }
        }
    }
}
}   // namespace ns_ProcessLists_ReferDestructorNullOut
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f09430  game/ai/ProcessLists.cpp:3655
namespace ns_ProcessLists_TurnOffMovementinHigh {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An actor.  src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    void ClearPath();
};


// A position in a BSTArray of actor handles.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apItem) : pItem(apItem) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*& Get() { return pItem; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *pItem; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& arOther) const { return pItem != arOther.pItem; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pItem;
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pFirst = nullptr;
        if (size) {
            pFirst = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data);
        }
        return Unknown_Iterator(pFirst);
    }
    Unknown_Iterator end()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pLast;
        if (size == 0) {
            pLast = nullptr;
        } else {
            pLast = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data) + size;
        }
        return Unknown_Iterator(pLast);
    }
};




struct PositionPlayerEvent;



template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};


// The lists of actors by process level.  src: PC_PDB_2019 ProcessLists (layout)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void TurnOffMovementinHigh();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown_HandleArray HighActorHandleArray;
};

// Clears the path of every high-process actor.
// src: PC_PDB_2019 0x140f09430
void ProcessLists::TurnOffMovementinHigh()
{
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            spactor->ClearPath();
        }
    }
}
}   // namespace ns_ProcessLists_TurnOffMovementinHigh

// @f4 0x140f09680  game/ai/ProcessLists.cpp:4047
namespace ns_ProcessLists_GetAlarmRunningOnPlayer {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d828a0
    bool IsAlarmed();

    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t pPendingRegistersA_pBuffer;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t pSinksA_pBuffer;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    bool GetAlarmRunningOnPlayer() const;

    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // 58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // 70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // 88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // a0  the four arrays above
};

// src: PC_PDB_2019 0x140f09680
// Tells whether any actor of the four process lists is an alarmed one with flag bit 30 set.
bool ProcessLists::GetAlarmRunningOnPlayer() const
{
    bool bAlarm = false;

    // Walk the four process lists.
    for (auto pArray : AllProcessArrays)
    {
        if (!pArray)
            continue;

        // Walk the handles of the actors in this list.
        for (auto it = pArray->GetFirst(), itEnd = pArray->GetPastLast(); it != itEnd; ++it)
        {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
            BSPointerHandle<Actor> hactor = *itCurrent;

            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));

            // An actor with flag bit 30 set that is alarmed ends the search.
            // Q14: the bit is shifted down and tested as a byte; a mask test on the whole flags word is one byte
            // shorter.
            if (spactor && ((uint8_t)(spactor->m_uFlags >> 30) & 1) && spactor->IsAlarmed())
            {
                bAlarm = true;
                break;
            }
        }
    }
    return bAlarm;
}
}   // namespace ns_ProcessLists_GetAlarmRunningOnPlayer

// @f4 0x140f097d0  game/ai/ProcessLists.cpp:2771
namespace ns_ProcessLists_AddActorToTempChangeList {
class Actor;
class TESObjectREFR;
class TESForm;

// src: PC_PDB_2019 (array layout and element types)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    enum { InvalidIndex = 0xFFFFFFFFu };

    uint32_t Find(const T& item) const {
        uint32_t index = InvalidIndex;
        for (uint32_t i = 0; i < size && index == InvalidIndex; ++i) {
            if (static_cast<const T*>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void PushBack(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != InvalidIndex)
            new (static_cast<T*>(data) + index) T(item);
    }
};

// src: PC_PDB_2019 (handle types in ProcessLists and TESObjectREFR)
template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}

    bool operator==(const BSPointerHandle& rhs) const {
        return handle.handle == rhs.handle.handle;
    }

    Handle handle;
};

// src: PC_PDB_2019 (base layout and GetHandle return type)
class TESForm {
public:
    virtual ~TESForm();
    void SetNeedToChangeProcess(bool needToChange);
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

private:
    std::aligned_storage<264, 8>::type referenceState;
};






struct BSTransformDeltaEvent;
struct bhkNonSupportContactEvent;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

// src: PC_PDB_2019 (Actor base classes and fields)
class Actor
    : public TESObjectREFR,
      public MagicTarget,
      public ActorState,
      public BSTEventSink<BSMovementDataChangedEvent>,
      public BSTEventSink<BSTransformDeltaEvent>,
      public BSTEventSink<BSSubGraphActivationUpdate>,
      public BSTEventSink<bhkCharacterMoveFinishEvent>,
      public BSTEventSink<bhkNonSupportContactEvent>,
      public BSTEventSink<bhkCharacterStateChangeEvent>,
      public IPostAnimationChannelUpdateFunctor,
      public BSTEventSource<MovementMessageUpdateRequestImmediate>,
      public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
      public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
      public BSTEventSource<ActorCPMEvent> {
public:
    // src: reasoned name from the flag set when adding an actor to the list
    enum { InTempChangeList = 0x200 };

    // The base reference is the primary polymorphic subobject.
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};





class ProcessLists
    : public BSTEventSink<PositionPlayerEvent>,
      public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddActorToTempChangeList(Actor* apActor);

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor> hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;
};

extern BSSpinLock TempChangeListLock;  // src: PC_PDB_2019 (TempChangeListLock)

// src: reasoned name for the memory context used by the temporary change list
enum MEM_CONTEXT { TempChangeListMemoryContext = 0x70 };

// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x140f097d0
void ProcessLists::AddActorToTempChangeList(Actor* apActor) {
    BSAutoLock<BSSpinLock> lock(&TempChangeListLock);
    BSPointerHandle<TESObjectREFR> hactor = apActor->GetHandle();

    if (TempShouldMoveArray.Find(hactor) == TempShouldMoveArray.InvalidIndex &&
        apActor->pCurrentProcess) {
        AutoMemContext context(TempChangeListMemoryContext);

        apActor->SetNeedToChangeProcess(true);
        TempShouldMoveArray.PushBack(hactor);
        apActor->m_uFlags |= Actor::InTempChangeList;

    }

}
}   // namespace ns_ProcessLists_AddActorToTempChangeList

// @f4 0x140f09ad0  game/ai/ProcessLists.cpp:4265
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_MoveActorsToJailMarker {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
    m_pObject = rhs.m_pObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }

  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
class Actor;
class DoorTeleportData;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const;
  float GetDistanceSqFromPoint(const NiPoint3 &) const;
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
  } PackData;
  void SetWaiting(bool);
};
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
enum PROCESS_TYPE {
  ProcessHigh,
  ProcessMiddleHigh,
  ProcessMiddleLow,
  ProcessLow
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorState[0x2d0];
  AIProcess *pCurrentProcess;
  void WaitforPlayerAtJailMarker(TESObjectREFR *, bool);
  PROCESS_TYPE GetCurrentProcessType() const;
  bool IsWaiting();
};
class PlayerCharacter : public Actor {
public:
  bool IsActorFollowingPlayer(Actor *);
};
extern PlayerCharacter *pPlayer_2;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs)
      : handle(rhs.handle) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {

      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

class TESObjectCELL;
class DoorTeleportData {
public:
  TESObjectCELL* pTransitionCell;
  BSPointerHandle<TESObjectREFR> hLinkedDoor;
  const NiPoint3 &GetTeleportPosition();
};


template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *items() const { return static_cast<T *>(this->data); }
  BSTArrayIterator<T> begin() const {
    return BSTArrayIterator<T>(!size ? 0 : items());
  }
  BSTArrayIterator<T> end() const {
    return BSTArrayIterator<T>(!size ? 0 : items() + size);
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
  explicit BSScrapArray(unsigned reserve) {
    InitialReserve(Functor(this), reserve, sizeof(T));
  }
  ~BSScrapArray() {
    T *p = items();
    if (p) {
      if (size) {
        size_t left = size;
        do {
          p->~T();
          ++p;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  void Add(const T &value) {
    unsigned index;
    {
      Functor f(this);
      index = AddUninitialized(f, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (items() + index) T(value);
  }
  unsigned Find(const T &value) const {
    unsigned result = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && result == ~0u; ++i)
      if (items()[i] == value)
        result = static_cast<unsigned>(i);
    return result;
  }
};
class ProcessLists {
public:
  typedef BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HandleArray;
  char processState[0x40];
  HandleArray HighActorHandleArray, LowActorHandleArray,
      MiddleHighActorHandleArray, MiddleLowActorHandleArray;
  HandleArray *AllProcessArrays[4];
  void MoveActorsToJailMarker(TESObjectREFR *apDoor,
                              TESObjectREFR *apMarkercheck, bool abSetWaiting);
};
// src: PC_PDB_2019 0x140f09ad0
void ProcessLists::MoveActorsToJailMarker(TESObjectREFR *apDoor,
                                          TESObjectREFR *apMarkercheck,
                                          bool abSetWaiting) {
  typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
  BSScrapArray<NiPointer<Actor>> actorsmoved(HighActorHandleArray.size);
  for (unsigned process = 0; process < 4; ++process) {
    HandleArray *list = AllProcessArrays[process];
    if (!list)
      continue;
    NiPointer<Actor> spfirst;
    ActorHandles::GetSmartPointer(
        static_cast<const BSPointerHandle<Actor> &>(list->items()[0]), spfirst);
    for (BSPointerHandle<Actor> hactor : *list) {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor;
      if (!actor)
        continue;
      if (actorsmoved.Find(spactor) == ~0u &&
          pPlayer_2->IsActorFollowingPlayer(actor) && apDoor) {
        actor->WaitforPlayerAtJailMarker(apDoor, abSetWaiting);
        Actor *first = spfirst;
        if (!first ||
            actor->GetCurrentProcessType() != first->GetCurrentProcessType())
          --process;
        actorsmoved.Add(spactor);
      } else if (actor->IsWaiting()) {
        TESPackage *package = AIProcess_GetPackageThatIsRunning_2(actor->pCurrentProcess);
        if (((package->PackData.iPackFlags >> 16) & 1) && apMarkercheck) {
          const BSPointerHandle<TESObjectREFR> handle =
              apMarkercheck->GetTeleport()->hLinkedDoor;
          NiPointer<TESObjectREFR> spinsideprison;
          BSPointerHandleManagerInterface<
              TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                             spinsideprison);
          TESObjectREFR *inside = spinsideprison;
          if (inside) {
            DoorTeleportData *teleport = inside->GetTeleport();
            if (teleport && !(actor->GetDistanceSqFromPoint(
                                  teleport->GetTeleportPosition()) >= 40000.0f))
              package->SetWaiting(false);
          }
        }
      }
    }
  }
}
}   // namespace ns_ProcessLists_MoveActorsToJailMarker
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f09e60  game/ai/ProcessLists.cpp:4342
namespace ns_ProcessLists_MoveActorsToReference {
class Actor;
class TESObjectREFR;
inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit) {
  return ((auiFlags >> auiBit) & 1) != 0;
}

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

class ActorValueInfo;
class ActorValue {
public:
  char valuesBeforeWaiting[0x278];
  ActorValueInfo *pWAITING_FOR_PLAYER;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue();
  virtual void ModActorValue();
  virtual void RestoreActorValue();
  virtual void GetModifier();
  virtual void SetActorValue(const ActorValueInfo &, float);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
struct ActorMethods {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
  void *actorMethods[61];
  bool (*IsInCombat)(const Actor *);
  void (*UpdateCombat)(Actor *);
  void (*StopCombat)(Actor *);
};
enum PROCESS_TYPE { kHighProcess = 0 };
class Actor : public TESObjectREFR {
public:
  char eventInterfaces[0x28];
  ActorValueOwner values;
  char actorState[0x270];
  unsigned m_uFlags;
  char processData[0x168];
  unsigned actorFlagsLow : 16;
  unsigned commandedActor : 1;
  const ActorMethods &Methods() const {
    return **reinterpret_cast<const ActorMethods *const *>(this);
  }
  float GetWaitingForPlayer() const {
    ActorValueInfo &waiting =
        *BSTSingletonImplicit<ActorValue>::QInstance().pWAITING_FOR_PLAYER;
    return values.GetActorValue(waiting);
  }
  void ClearWaitingForPlayer() {
    ActorValueInfo &waiting =
        *BSTSingletonImplicit<ActorValue>::QInstance().pWAITING_FOR_PLAYER;
    values.SetActorValue(waiting, 0.0f);
  }
  void EndInterruptPackage(bool);
  void EvaluatePackage(bool, bool);
  bool IsFollowing(Actor *);
  bool ShouldEscortPlayerToRef(TESObjectREFR &);
  bool IsEscortingPlayer();
  void ClearPath();
  PROCESS_TYPE GetCurrentProcessType() const;
  void WarpActorAndFollowers(TESObjectREFR *, bool, bool, bool);
  bool MoveToSafePoint(bool);
};
extern Actor *pPlayer_2;
class ProcessLists {
public:
  char processState[0xa0];
  BSTArray<ActorHandle> *AllProcessArrays[4];
  void MoveActorsToReference(TESObjectREFR *, bool, TESObjectREFR *);
};
// src: PC_PDB_2019 0x140f09e60
void ProcessLists::MoveActorsToReference(TESObjectREFR *apMarker,
                                         bool abCommandedUseHorseMarker,
                                         TESObjectREFR *apHorseMarker) {
  if (!apMarker)
    return;
  for (BSTArray<ActorHandle> *list : AllProcessArrays) {
    if (!list)
      continue;
    for (ActorHandle hactor : *list) {
      NiPointer<Actor> spactor;
      ActorManager::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor;
      if (!actor || actor->Methods().IsDead(actor, true))
        continue;
      actor->EndInterruptPackage(false);
      if (IsBitSet(actor->m_uFlags, 26) && actor->Methods().IsInCombat(actor)) {
        actor->Methods().StopCombat(actor);
        actor->EvaluatePackage(true, false);
      }
      if (actor->IsFollowing(pPlayer_2) ||
          actor->ShouldEscortPlayerToRef(*apMarker) ||
          actor->GetWaitingForPlayer() > 0) {
        int before = actor->GetCurrentProcessType();
        if (abCommandedUseHorseMarker && actor->commandedActor && apHorseMarker)
          actor->WarpActorAndFollowers(apHorseMarker, false, false, true);
        else
          actor->WarpActorAndFollowers(apMarker, false, false, true);
        int after = actor->GetCurrentProcessType();
        if (before == 0 && after == 0)
          actor->MoveToSafePoint(false);
        if (actor->GetWaitingForPlayer() > 0) {
          actor->ClearWaitingForPlayer();
          actor->EvaluatePackage(false, false);
        }
      } else if (actor->IsEscortingPlayer()) {
        actor->ClearPath();
      }
    }
  }
}
}   // namespace ns_ProcessLists_MoveActorsToReference

// @f4 0x140f0a0e0  game/ai/ProcessLists.cpp:4311
namespace ns_ProcessLists_MoveFollowersOnToPlayer {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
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

    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreBounds, bool abIgnorePortals,
        bool abUseEditorLocation) const;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d85230
    void WarpActorAndFollowers(TESObjectREFR* apTarget, bool abMatchRotation, bool abResetLoaded, bool abWarpFollowers);
};

// src: RTTI (PlayerCharacter: its Actor base is at 0; its own members are not used here)
class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019 0x140ea2270
    bool IsActorFollowingPlayer(Actor* apActor);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


extern PlayerCharacter* pPlayer_2;   // the player

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void MoveFollowersOnToPlayer();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0a0e0
// Warps every living follower of the player that is too far away to the player.
void ProcessLists::MoveFollowersOnToPlayer()
{
    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the function longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            // A living follower more than 350 units away from the player is warped to the player.
            if (!spactor->IsDead(false) && pPlayer_2->IsActorFollowingPlayer(spactor)
                && pPlayer_2->GetDistanceSqFromReference(spactor, false, false, true) > 350.0f * 350.0f)
            {
                spactor->WarpActorAndFollowers(pPlayer_2, false, false, true);
            }
        }
    }
}
}   // namespace ns_ProcessLists_MoveFollowersOnToPlayer

// @f4 0x140f0a200  game/ai/ProcessLists.cpp:4327
namespace ns_ProcessLists_UpdateFollowersPackages {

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

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};






class PlayerCharacter
{
public:
    bool IsActorFollowingPlayer(Actor* apActor);   // src: PC_PDB_2019 0x140ea2270
};
extern PlayerCharacter* pPlayer_2;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateFollowersPackages();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor> hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0a200
void ProcessLists::UpdateFollowersPackages()
{
    BSTArray<BSPointerHandle<Actor> >::iterator current(0);
    BSTArray<BSPointerHandle<Actor> >::iterator last(0);
    for (current = HighActorHandleArray.begin(), last = HighActorHandleArray.end(); current != last; ++current)
    {
        BSPointerHandle<Actor> hactor = *current;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor)
        {
            if (pPlayer_2->IsActorFollowingPlayer(spactor))
                spactor->EvaluatePackage(false, false);
        }
    }
}
}   // namespace ns_ProcessLists_UpdateFollowersPackages

// @f4 0x140f0abf0  game/ai/ProcessLists.cpp:4100
namespace ns_ProcessLists_RemoveAllCrimesforAnActor {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    if (!((_InterlockedDecrement(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
struct FormHeader {
  virtual ~FormHeader();
  char formData[0x12];
  unsigned char formType;
  char formTail[5];
};
struct WorldReference : FormHeader, NiRefObject {};
struct ReferencePtr {
  ~ReferencePtr() { release(); }
  WorldReference *ptr;
  ReferencePtr() : ptr(0) {}
  void release() {
    if (ptr)
      ptr->release();
  }
  void assign(WorldReference *value) {
    if (ptr != value) {
      WorldReference *old = ptr;
      if (value)
        _InterlockedIncrement(&value->m_uiRefCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
};
struct ObjectHandle {
  unsigned value;
};
struct ReferenceEntry {
  unsigned state, next;
  NiRefObject *object;
};
extern ReferenceEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);

class Actor : public WorldReference {};
void Actor_SetAngryAtPlayer(Actor *, bool);
struct Crime {
  unsigned iRefCount, ecrime;
  ObjectHandle hCrimetarget, hCriminal;
  char reportData[0x50];
  TESFaction *pCrimeFaction;
};
typedef BSSimpleList<Crime *> CrimeList;
void BSSimpleList_Crime_dtor(CrimeList *);
static inline void releaseNode(CrimeList *node) {
  node->m_pkNext = 0;
  BSSimpleList_Crime_dtor(node);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(node, false);
}
static inline void removeCrime(CrimeList &head, Crime *ref) {
  if (head.m_pkNext || head.m_item) {
    CrimeList *node = &head;
    CrimeList *previous = &head;
    do {
      if (node->m_item == ref) {
        if (node == &head) {
          CrimeList *second = head.m_pkNext;
          if (second) {
            head.m_pkNext = second->m_pkNext;
            head.m_item = second->m_item;
            releaseNode(second);
          } else {
            head.m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          releaseNode(node);
        }
        break;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}

struct ProcessLists {
  char processState[0xc0];
  CrimeList *GlobalCrimeListArray[7];
  void RemoveAllCrimesforAnActor(Actor *apActor);
  bool IsEnemyFactionofOtherCrime(TESFaction *, Crime *);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
// src: PC_PDB_2019 0x140f0abf0
void ProcessLists::RemoveAllCrimesforAnActor(Actor *apActor) {
  for (auto list : GlobalCrimeListArray) {
    for (CrimeList *it = list; it;) {
      Crime *crime = it->m_item;
      if (!crime)
        break;
      ReferencePtr criminal;
      {
        unsigned raw = crime->hCriminal.value;
        if (raw) {
          unsigned index = raw & 0x1fffff;
          unsigned generation = raw & 0x3e00000;
          ReferenceEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
          NiRefObject *object = entry.object;
          WorldReference *reference = static_cast<WorldReference *>(object);
          criminal.assign(reference);
          if (!(entry.state & 0x4000000) ||
              (entry.state & 0x3e00000) != generation ||
              (static_cast<unsigned>(criminal.ptr->m_uiRefCount) >> 11) != index)
            criminal.assign(0);
        } else {
          criminal.assign(0);
        }
      }

      if (criminal.ptr == apActor) {
        TESFaction *faction = crime->pCrimeFaction;
        if (faction && !BSTSingletonSDMBase_pinstanceS_ProcessLists->IsEnemyFactionofOtherCrime(faction, crime))
          faction->SetPCAnEnemy(0, false);
        ReferencePtr victim;
        {
          unsigned raw = crime->hCrimetarget.value;
          if (raw) {
            unsigned index = raw & 0x1fffff;
            unsigned generation = raw & 0x3e00000;
            ReferenceEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            NiRefObject *object = entry.object;
            WorldReference *reference = static_cast<WorldReference *>(object);
            victim.assign(reference);
            if (!(entry.state & 0x4000000) ||
                (entry.state & 0x3e00000) != generation ||
                (static_cast<unsigned>(victim.ptr->m_uiRefCount) >> 11) != index)
              victim.assign(0);
          } else {
            victim.assign(0);
          }
        }
        if (victim.ptr) {
          Actor *actor =
              victim.ptr->formType == 65 ? static_cast<Actor *>(victim.ptr) : 0;
          if (actor)
            Actor_SetAngryAtPlayer(actor, false);
        }
        removeCrime(*list, crime);
        it = list;
      } else
        it = it->m_pkNext;
    }
  }
}
}   // namespace ns_ProcessLists_RemoveAllCrimesforAnActor

// @f4 0x140f0afb0  game/ai/ProcessLists.cpp:4131
namespace ns_ProcessLists_GetNumberofCrimes {

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};


template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace PackageNS { enum CRIME_TYPE { CRIME_TYPE_FIRST = 0 }; }

class Crime
{
public:
    char pad00[0xc];
    BSPointerHandle<Actor> hCriminal;       // 0x0c
};

class ProcessLists
{
public:
    int GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor* apActor);

    char pad00[0xc0];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];  // 0xc0
};

// src: PC_PDB_2019 0x140f0afb0
int ProcessLists::GetNumberofCrimes(PackageNS::CRIME_TYPE aeType, Actor* apActor)
{
    if ((unsigned int)aeType <= ::PackageNS::CRIME_TYPE_COUNT)
    {
        int iCount = 0;
        BSSimpleList<Crime*>* pNode = GlobalCrimeListArray[aeType];
        if (pNode)
        {
            if (!apActor)
            {
                do
                {
                    if (pNode->m_item)
                        iCount++;
                    pNode = pNode->m_pkNext;
                } while (pNode);
            }
            else
            {
                do
                {
                    Crime* pCrime = pNode->m_item;
                    if (!pCrime)
                        break;
                    BSPointerHandle<Actor> hCriminal = pCrime->hCriminal;
                    NiPointer<Actor> spcriminal;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCriminal, spcriminal);
                    if (spcriminal.m_pObject == apActor)
                        iCount++;
                    pNode = pNode->m_pkNext;
                } while (pNode);
            }
        }
        return iCount;
    }
    return 0;
}
}   // namespace ns_ProcessLists_GetNumberofCrimes

// @f4 0x140f0b0d0  game/ai/ProcessLists.cpp:3924
namespace ns_ProcessLists_GetCrimeinGlobalCrimeList_Actor {

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits = 21, unsigned AgeBits = 5>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<>>
class BSPointerHandle {
    Handle handle;
};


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

namespace PackageNS {
enum CRIME_TYPE : int { kLastCrimeType = 7, kCrimeTypeCount };
}

class ProcessLists {
public:
    Crime* GetCrimeinGlobalCrimeList(Actor* criminal, TESObjectREFR* item, PackageNS::CRIME_TYPE type);

private:
    uint8_t processListsState[0xC0];
    BSSimpleList<Crime*>* crimes[PackageNS::kCrimeTypeCount];
};

// src: PC_PDB_2019 0x140f0b0d0
Crime* ProcessLists::GetCrimeinGlobalCrimeList(Actor* apCriminal, TESObjectREFR* apVictim, PackageNS::CRIME_TYPE type) {
    if (static_cast<unsigned>(type) <= PackageNS::kLastCrimeType) {
        Crime* result = nullptr;
        BSSimpleList<Crime*>* node = crimes[type];
        while (node && node->m_item && !result) {
            Crime* crime = node->m_item;
            node = node->m_pkNext;
            if (crime) {
                const BSPointerHandle<Actor> criminalHandle = crime->criminal;
                NiPointer<Actor> spcriminal;
                BSPointerHandleManagerInterface<Actor>::GetSmartPointer(criminalHandle, spcriminal);
                const BSPointerHandle<TESObjectREFR> itemHandle = crime->item;
                NiPointer<TESObjectREFR> spcrimeRef;
                BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(itemHandle, spcrimeRef);
                if (spcriminal.get() == apCriminal && spcrimeRef.get() == apVictim)
                    result = crime;
            }
        }
        return result;
    }
    return nullptr;
}
}   // namespace ns_ProcessLists_GetCrimeinGlobalCrimeList_Actor

// @f4 0x140f0b2a0  game/ai/ProcessLists.cpp:3835
namespace ns_ProcessLists_UpdateTheCrimeList {
class Crime;
class TESFaction;

extern bool Crime_ShouldCrimeBeRemoved(Crime *self);
extern bool Crime_IsCrimeViolent(Crime *self);
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag);
extern void TESFaction_SetPCAnEnemy(TESFaction *self, bool abVal, bool abClearCrime);
extern void Crime_ClearActorKnowList(Crime *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern bool TESFaction_GetPCAnEnemy(TESFaction *self);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern void BSSimpleList_Crime_dtor(BSSimpleList<Crime *> *);
extern void Crime_dtor(Crime *);
extern unsigned MemoryManager_Instance_uiinitFence, hPlayer_2;
extern char MemoryManager_Instance_cbuffer[];
extern const char *sWitnessKilled_uValue_str, *sRemoveCrimeGold_uValue_str;

struct ActorVTable {
  void *beforeModifyCrimeGold[216];
  void (*ModifyCrimeGold)(Actor *, TESFaction *, bool, int);
};


template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
    if (m_pObject) {
      m_pObject->IncRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }

  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }

  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}

  unsigned int iBits;
};


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> struct BSPointerHandleSmartPointer : NiPointer<T> {
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
struct FullName {
  struct Table {
    void *baseMethods[8];
    const char *(*GetFullName)(FullName *);
  } *vtable;
};
class TESFaction {
public:
  char form[32];
  FullName fullName;
};
class Crime {
public:
  unsigned iRefCount, ecrime;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hCrimetarget;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCriminal;
  char reportedAndStolenItem[24];
  struct {
    void *data;
    unsigned capacity, reserved, size;
  } pActorsknowofCrime;
  char ownershipAndTiming[24];
  unsigned iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  char removalAndValue[12];
  bool bProcessed;
};

inline void FreeCrimeMemory(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
}
typedef BSSimpleList<Crime *> CrimeList;
class ProcessLists {
  char eventSinkAndSemaphore[24];
  float fCrimeUpdateTimer;
  char processStateAndArrays[164];
  CrimeList *GlobalCrimeListArray[7];

public:
  void UpdateTheCrimeList();
};

// src: PC_PDB_2019 0x140f0b2a0
void ProcessLists::UpdateTheCrimeList() {
  unsigned goldRemoved = 0;
  TESFaction *lastFaction = 0;
  for (auto head : GlobalCrimeListArray) {
    CrimeList *node = head;
    while (node && (node->m_pkNext || node->m_item)) {
      Crime *crime = node->m_item;
      if (crime->bProcessed) {
        if (Crime_ShouldCrimeBeRemoved(crime)) {
          BSPointerHandleSmartPointer<Actor> spcriminal(crime->hCriminal);
          BSPointerHandleSmartPointer<TESObjectREFR> sptarget(
              crime->hCrimetarget);

          TESFaction *faction = crime->pCrimeFaction;
          if (faction) {
            if (spcriminal.m_pObject)
              (*reinterpret_cast<ActorVTable **>(spcriminal.m_pObject))
                  ->ModifyCrimeGold(spcriminal.m_pObject, faction,
                                    Crime_IsCrimeViolent(crime),
                                    -static_cast<int>(crime->iCrimeGoldAdded));
            if (sptarget.m_pObject) {
              Actor *actor = sptarget.m_pObject->cFormType == 65
                                 ? static_cast<Actor *>(sptarget.m_pObject)
                                 : 0;
              if (actor)
                Actor_SetAngryAtPlayer(actor, false);
            }
            lastFaction = crime->pCrimeFaction;
            if (crime->pActorsknowofCrime.size > 0 || crime->ecrime == PackageNS::CRIME_TYPE_ATTACK)
              goldRemoved += crime->iCrimeGoldAdded;
            TESFaction_SetPCAnEnemy(lastFaction, false, false);
          }
          Crime_ClearActorKnowList(crime);
          if (head->m_pkNext || head->m_item) {
            CrimeList *node = head;
            for (CrimeList *previous = head; node; node = node->m_pkNext) {
              if (node->m_item == crime) {
                if (node == head) {
                  CrimeList *next = head->m_pkNext;
                  if (next) {
                    head->m_pkNext = next->m_pkNext;
                    head->m_item = next->m_item;
                    next->m_pkNext = 0;
                    BSSimpleList_Crime_dtor(next);
                    FreeCrimeMemory(next);
                  } else
                    head->m_item = 0;
                } else {
                  previous->m_pkNext = node->m_pkNext;
                  node->m_pkNext = 0;
                  BSSimpleList_Crime_dtor(node);
                  FreeCrimeMemory(node);
                }
                break;
              }
              previous = node;
            }
          }
          Crime_dtor(crime);
          FreeCrimeMemory(crime);
          node = head;
          continue;
        }
        if (crime->pCrimeFaction && !TESFaction_GetPCAnEnemy(crime->pCrimeFaction) &&
            crime->pActorsknowofCrime.size > 0 &&
            crime->hCriminal.iBits == hPlayer_2)
          TESFaction_SetPCAnEnemy(crime->pCrimeFaction, true, true);
        node = node->m_pkNext;
      } else {
        node = node->m_pkNext;
      }
    }
  }
  if (goldRemoved) {
    char strTemp[260];
    BSsprintf_char_uint64(strTemp, sizeof(strTemp), "%s %u %s %s", sWitnessKilled_uValue_str,
                  goldRemoved, sRemoveCrimeGold_uValue_str,
                  lastFaction ? lastFaction->fullName.vtable->GetFullName(
                                    &lastFaction->fullName)
                              : "None");
    SendHUDMessage_ShowHUDMessage(strTemp, 0, true, true);
  }
  fCrimeUpdateTimer = 1.0f;
}
}   // namespace ns_ProcessLists_UpdateTheCrimeList

// @f4 0x140f0b820  game/ai/ProcessLists.cpp:4231
namespace ns_ProcessLists_RemoveActorInCombatFollowerFleeTargetLists {
class Actor;
class CombatController;
class ExtraDataList;
class TESPackage;
class TESObjectREFR;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};


template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class ExtraDataList {
public:
    void RemoveFollower(ActorHandle ahActor);
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class CombatController {
public:
    void RemoveTarget(Actor* apActor);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsFleeing();
    void RemoveFleeTarget(TESObjectREFR* apRef);
    ActorHandle GetActorHandle();

    char data30[0x100 - 0x30];
    BSTSmartPointer<ExtraDataList> spExtraList;
    char data108[0x328 - 0x108];
    CombatController* pCombatController;
};

class PlayerCharacter : public Actor {
};
extern PlayerCharacter* pPlayer_2;

class ProcessLists {
public:
    void RemoveActorInCombatFollowerFleeTargetLists(Actor* apActor);

    char data00[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f0b820
void ProcessLists::RemoveActorInCombatFollowerFleeTargetLists(Actor* apActor)
{
    for (BSTArray<ActorHandle>* pArray : AllProcessArrays) {
        if (pArray) {
            for (ActorHandle hactor : *pArray) {
                NiPointer<Actor> spactor;
                ActorManager::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    if (spactor->IsFleeing())
                        spactor->RemoveFleeTarget(apActor);
                    if (spactor->pCombatController)
                        spactor->pCombatController->RemoveTarget(apActor);
                    if (apActor)
                        spactor->spExtraList->RemoveFollower(apActor->GetActorHandle());
                }
            }
        }
    }
    if (apActor)
        pPlayer_2->spExtraList->RemoveFollower(apActor->GetActorHandle());
}
}   // namespace ns_ProcessLists_RemoveActorInCombatFollowerFleeTargetLists

// @f4 0x140f0b9b0  game/ai/ProcessLists.cpp:4164
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_BuildFollowerListRecursive {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140f0b9b0 (function name, parameters and locals)
// src: PDB 1.10.155 (classes, bases, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectREFR;
class Actor;
class TESBoundObject;

// src: PDB 1.10.155 (class, the base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr and the conversion)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr);

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, the member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the base, the constructors and the assignments)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) { this->iBits = aiVal; }

    const BSPointerHandle& operator=(unsigned int aiVal)
    {
        this->iBits = aiVal;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;         // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters, both overloads); the bodies as the game's
// own copies have them: the entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <class Manager>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >
    : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignments, the dereference
// and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};




class ExtraFollower;

// src: PDB 1.10.155 (class, the base, the members; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraFollower* GetFollowerExtra();

    uint8_t unknown004[0x4];
    uint8_t unknown008[0x18];
    BSReadWriteLock ExtraRWLock; // 20
};


class BGSInventoryList;

// src: PDB 1.10.155 (class, the bases, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell; // b8
    OBJ_REFR data;              // c0
    LOADED_REF_DATA* pLoadedData;    // f0
    BGSInventoryList* pInventoryList; // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 100
    unsigned short usRefScale;  // 108
    unsigned char eModelState;  // 10a
    bool bPredestroyed;         // 10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    TESPackage* GetCurrentPackage() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, the base, the constructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end, operator[], AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (class, the nested FollowerInfo with its members, the array; the size, 0x30)
class ExtraFollower
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor; // 00
        float fIntendedFollowDistance;                                // 04
    };

    uint8_t unknown000[0x18];
    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray; // 18
};

// src: PDB 1.10.155 (enumeration)
enum PTYPE
{
    PTYPE_NONE = -1,
    PTYPE_EXPLORE = 0,
    PTYPE_FOLLOW = 1,
    PTYPE_ESCORT = 2,
    PTYPE_EAT = 3,
    PTYPE_SLEEP = 4,
    PTYPE_WANDER = 5,
    PTYPE_TRAVEL = 6,
    PTYPE_ACCOMPANY = 7,
    PTYPE_COUNT = 0x2d
};



// src: PDB 1.10.155 (class, the members; the size, 0x218)
class ProcessLists
{
public:
    uint8_t unknown000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray; // 40
    uint8_t unknown058[0x1c0];

    void BuildFollowerListRecursive(Actor* apActor, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& aReturnArray);
};

// src: PC_PDB_2019 0x140f0b9b0
void ProcessLists::BuildFollowerListRecursive(Actor* apActor, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& aReturnArray)
{
    if (apActor)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(apActor->spExtraList->ExtraRWLock);
        ExtraFollower* pFollowerExtra = apActor->spExtraList->GetFollowerExtra();
        if (pFollowerExtra)
        {
            for (auto& followerInfo : pFollowerExtra->ActorFollowerArray)
            {
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor = followerInfo.hActor;
                int iFoundIndex = -1;
                for (unsigned int uiIndex = 0; uiIndex < aReturnArray.size && iFoundIndex == -1; ++uiIndex)
                {
                    if (aReturnArray[uiIndex] == hactor) iFoundIndex = uiIndex;
                }
                if (iFoundIndex == -1)
                {
                    aReturnArray.Add(hactor);
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
                    BuildFollowerListRecursive(spactor.getPtr(), aReturnArray);
                }
            }
        }
    }

    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarg(spactor->GetCurrentPackageTarget());
            if (spactor->GetCurrentPackage() && (spactor->GetCurrentPackage()->PackData.cPackType == PTYPE_ESCORT || spactor->GetCurrentPackage()->PackData.cPackType == PTYPE_ACCOMPANY) && sptarg.getPtr() == apActor)
            {
                int iFoundIndex = -1;
                for (unsigned int uiIndex = 0; uiIndex < aReturnArray.size && iFoundIndex == -1; ++uiIndex)
                {
                    if (aReturnArray[uiIndex] == hactor) iFoundIndex = uiIndex;
                }
                if (iFoundIndex == -1)
                {
                    aReturnArray.Add(hactor);
                    BuildFollowerListRecursive(spactor.getPtr(), aReturnArray);
                }
            }
        }
    }
}
}   // namespace ns_ProcessLists_BuildFollowerListRecursive
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f0c0d0  game/ai/ProcessLists.cpp:1103
namespace ns_ProcessLists_RunActorUpdates {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> RefManager;
class Actor;
class ProcessLists;
extern void BGSAIOperationsMeter_NewFrame(BGSAIOperationsMeter *self);
extern void ProcessLists_CountFullyEnabledHighProcessActors(ProcessLists *self);
extern void ProcessLists_UpdateHighListTargets(ProcessLists *self);
extern void ProcessLists_RunActorUpdate(ProcessLists *self, class Actor *apActor,
                          bool abOnlyPackages, float afTimeDelta);
extern void AIProcessUtils_ClearWanderStarted();
extern void ProcessLists_DisableExcessDeadActors(ProcessLists *self, float afDeltaTime);
extern void AIProcessUtils_UpdateGreetingIdleChatterTickets();
extern void MenuTopicManager_UpdateSpeaker(MenuTopicManager *self);

extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern float appTimer_fDelta;
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};

struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<RefHandle> Iterator;
  Iterator begin() const {
    RefHandle *first = nullptr;
    if (size)
      first = static_cast<RefHandle *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    RefHandle *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<RefHandle *>(data) + size;
    return Iterator(last);
  }
};
class ProcessLists {
  char processState[64];
  ActorHandleArray HighActorHandleArray;
  char otherProcessLists[444];
  bool bRunSchedules;

public:
  void RunActorUpdates(float afTimeDelta, bool abOnlyPackages);
};

// src: PC_PDB_2019 0x140f0c0d0
void ProcessLists::RunActorUpdates(float afTimeDelta, bool abOnlyPackages) {
  ScopedMemoryContext context(109);
  BGSAIOperationsMeter_NewFrame(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter);
  ProcessLists_CountFullyEnabledHighProcessActors(this);
  if (bRunSchedules) {
    ProcessLists_UpdateHighListTargets(this);
    if (afTimeDelta > 0.0f) {
      for (auto hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        if (spactor.ptr)
          ProcessLists_RunActorUpdate(this, spactor.ptr, abOnlyPackages, afTimeDelta);
      }
    }
    AIProcessUtils_ClearWanderStarted();
    ProcessLists_DisableExcessDeadActors(this, appTimer_fDelta);
    AIProcessUtils_UpdateGreetingIdleChatterTickets();
    MenuTopicManager_UpdateSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
  }
}
}   // namespace ns_ProcessLists_RunActorUpdates

// @f4 0x140f0c260  game/ai/ProcessLists.cpp:1589
namespace ns_ProcessLists_QueueActorProcesses {




template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
    Handle handle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};



template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T items[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->items + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->items;
            }
            return *this;
        }

        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0)
    {}
    ~BSTObjectArena();

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->items + N && pTail->pNext)
            p = pTail->pNext->items;
        return iterator(p, 0);
    }

    bool empty() const { return uiSize == 0; }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

namespace BSJobs
{
    enum SyncType
    {
        kSyncStart = 1,
        kSyncEnd = 2
    };

    class JobList
    {
    public:
        void InsertSyncPoint(SyncType aeType);
    };
}

class ProcessLists
{
public:
    void QueueActorProcesses(BSJobs::JobList& arProcessJobList, BSJobs::JobList& arSGUpdateJobList);
    void UpdateReferenceMuzzleFlashes(BSJobs::JobList& arSGUpdateJobList, float afDelta);

private:
    char reserved[0x216];
    bool bRunAnimations;
};


class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

typedef BSTObjectArena<BSPointerHandle<Actor>, BSTObjectArenaScrapAlloc, 32> ActorHandleArena;

struct ActorJobAdder
{
    ProcessLists* pLists;
    BSJobs::JobList& rProcessJobs;
    BSJobs::JobList& rSGUpdateJobs;
};

struct GatherDependentActors
{
    ActorHandleArena& rHandles;
    ActorJobAdder& rAddJobs;
};

struct VisitReferenceHandle
{
    const GatherDependentActors& rGather;
};

class ReferenceHandleTable
{
public:
    void ForEach(const GatherDependentActors& arGather) const;
};

struct DependentReferenceIndex
{
    BSReadWriteLock lock;
    char lockState[0xf];
    ReferenceHandleTable handles;
};

struct ReferenceRegistry
{
    char reserved[0xe0];
    DependentReferenceIndex dependentReferences;
};

extern "C" ReferenceRegistry* pLoadedReferenceCollection;
extern "C" VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" float appTimer_fDelta;

void BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(const ReferenceHandleTable* apHandles, const VisitReferenceHandle& arVisit);
void ProcessLists_lambda_50f535b0_operator_call(const ActorJobAdder* apAddJobs, const NiPointer<Actor>& arActor);

inline void ReferenceHandleTable::ForEach(const GatherDependentActors& arGather) const
{
    VisitReferenceHandle visit = { arGather };
    BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(this, visit);
}

// src: PC_PDB_2019 0x140f0c260
void ProcessLists::QueueActorProcesses(BSJobs::JobList& arProcessJobList, BSJobs::JobList& arSGUpdateJobList)
{
    ActorJobAdder addJobs = { this, arProcessJobList, arSGUpdateJobList };
    if (!bRunAnimations)
        return;

    ActorHandleArena dependentA;
    GatherDependentActors gather = { dependentA, addJobs };
    {
        DependentReferenceIndex& index = pLoadedReferenceCollection->dependentReferences;
        BSAutoReadLock lock(&index.lock);
        index.handles.ForEach(gather);
    }

    if (!dependentA.empty()) {
        arProcessJobList.InsertSyncPoint(BSJobs::kSyncStart);
        arProcessJobList.InsertSyncPoint(BSJobs::kSyncEnd);
        arSGUpdateJobList.InsertSyncPoint(BSJobs::kSyncStart);
        arSGUpdateJobList.InsertSyncPoint(BSJobs::kSyncEnd);
        for (const BSPointerHandle<Actor>& handle : dependentA) {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
            ProcessLists_lambda_50f535b0_operator_call(&addJobs, spactor);
        }
    }

    const float fFrameTime = appTimer_fDelta;
    const float fDelta = fFrameTime * BSTSingletonSDMBase_pinstanceS_VATS->GetUpdateMult(0);
    UpdateReferenceMuzzleFlashes(arSGUpdateJobList, fDelta);
}
}   // namespace ns_ProcessLists_QueueActorProcesses

// @f4 0x140f0c580  game/ai/ProcessLists.cpp:1819
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_RunActorPrePhysicsUpdates {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  float SqrLength() const {
    __m128 squares = _mm_load_ps(&x);
    squares = _mm_mul_ps(squares, squares);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(squares);
  }
};

template <class T1, class T2> struct BSTTuple {
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &arOther) : first(arOther.first), second(arOther.second) {}
  T1 first;
  T2 second;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(uint32_t auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() const {
    T *pFirst;
    if (!size)
      pFirst = 0;
    else
      pFirst = static_cast<T *>(data);
    return iterator(pFirst);
  }
  iterator end() const {
    T *pLast;
    if (!size)
      pLast = 0;
    else
      pLast = static_cast<T *>(data) + size;
    return iterator(pLast);
  }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
    return uiIndex;
  }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(uint32_t auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

struct BSHandleRefObject;
struct BSHandleRefObjectVirtuals {
  void *pDestructor;
  void (*DeleteThis)(BSHandleRefObject *);
};
struct BSHandleRefObject {
  BSHandleRefObjectVirtuals *pHandleVirtuals;
  void DeleteThis() { pHandleVirtuals->DeleteThis(this); }
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}
  ~BSTSmartPointer() {
    T *pObject = pPointer;
    if (pObject) {
      if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
        delete pObject;
    }
  }
  T *operator->() const { return pPointer; }
  T *pPointer;
};

class Actor;
class AIProcess;
class hclBSWorld;
namespace BSJobs {
class JobList;
}

class bhkRagdollPenetrationUtil {
public:
  virtual ~bhkRagdollPenetrationUtil();
  bool Initialize(NiAVObject *apRoot, int aiGroup);
  void Update();
  long uiRefCount;
  char utilData[0x48 - 0xc];
  bool bNeedsInit;
};

class CFilter {
public:
  CFilter() {}
  CFilter(const CFilter &arOther) : uiFilter(arOther.uiFilter) {}
  unsigned GetSystemGroup() const { return uiFilter >> 16; }
  unsigned uiFilter;
};

class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *apWorld);
};

class bhkWorld {
public:
  char worldData[0x148];
  hclBSWorld *pClothWorld;
};


class AIProcess {
public:
  bhkNPCollisionObject *GetPoseBound() const;
  const BSTArray<BSClothExtraData *> *GetClothExtraDataCache(const Actor &arActor) const;
};

struct ActorVirtuals {
  void *slots0[139];
  NiAVObject *(*Get3D1)(const Actor *, bool);
  NiAVObject *(*Get3D)(const Actor *);
};
struct ActorStateVirtuals {
  void *slots0[36];
  unsigned (*GetKnockState)(const void *);
};
class ActorState {
public:
  ActorStateVirtuals *pVirtuals;
  unsigned GetKnockState() const { return pVirtuals->GetKnockState(this); }
};

class TESForm {
public:
  ActorVirtuals *pVirtuals;
  char formData[8];
  unsigned iFormFlags;
  char formData2[0xc];
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char angle[0x10];
  NiPoint3 location;
  char refData2[0x10a - 0xdc];
  unsigned char eModelState;
  char refData3[0x128 - 0x10b];
  ActorState actorState;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;

  bool TestFormFlag(unsigned auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
  bool IsDeleted() const { return TestFormFlag(21); }
  AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
  NiAVObject *Get3D(bool abFirstPerson) const { return pVirtuals->Get3D1(this, abFirstPerson); }
  NiAVObject *Get3D() const { return pVirtuals->Get3D(this); }
  CFilter GetCollisionFilter() const;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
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
};
extern bool Actor_GetRagdollPenetrationUtil(const Actor *self, BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen);
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos);
extern void ProcessListJobs_AddRagdollVelocityUpdateJob(BSJobs::JobList &arJobList, NiAVObject *apObj);
extern unsigned int JobListManager_QNumJobListManagerThreads();
extern void UpdatePoseBounds(const BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > &arActorAndPoseBoundA);

struct ActorScoreFunctor {};
extern unsigned ArrayPartitionRecursive_lambda_0877561c(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                              const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);
extern void ArrayQuickSortRecursive_lambda_0877561c(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                          const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class F, class A>
inline void ArrayQuickSortRecursive(BSTArray<T, A> &arArray, const F &arFunctor, unsigned auiLow, unsigned auiHigh) {
  if (auiLow < auiHigh) {
    unsigned uiPivot = ArrayPartitionRecursive_lambda_0877561c(arArray, arFunctor, auiLow, auiHigh);
    if (uiPivot > 0)
      ArrayQuickSortRecursive_lambda_0877561c(arArray, arFunctor, auiLow, uiPivot - 1);
    if (uiPivot < arArray.size - 1)
      ArrayQuickSortRecursive_lambda_0877561c(arArray, arFunctor, uiPivot + 1, auiHigh);
  }
}
template <class T, class F, class A> inline void ArrayQuickSort(BSTArray<T, A> &arArray, const F &arFunctor) {
  if (arArray.size > 1)
    ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

struct BSAutoReadLock {
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct RefHandleTable;
struct ClothRefVisitor {
  const NiPoint3 *pCameraPos;
  BSScrapArray<BSTTuple<Actor *, float> > *pActorAndDistSqrA;
};
struct ClothRefVisitorCall {
  const ClothRefVisitor *pFunctor;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(const RefHandleTable *self, const ClothRefVisitorCall &arFunctor);
struct RefHandleTable {
  void ForEach(const ClothRefVisitor &arFunctor) const {
    ClothRefVisitorCall call = {&arFunctor};
    BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(this, call);
  }
};
struct LockedRefHandleMap {
  BSReadWriteLock lock;
  void *pSentinel;
  RefHandleTable table;
  void ForEach(const ClothRefVisitor &arFunctor) {
    BSAutoReadLock locker(lock);
    table.ForEach(arFunctor);
  }
};
struct ClothRefOwner {
  char ownerData[0xe0];
  LockedRefHandleMap clothRefs;
};

class PlayerCharacter : public Actor {};

extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor *TESObjectREFR_pPlayerRefr;
struct PlayerCharacterPtr {
  PlayerCharacter *pPlayer;
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter &operator*() const { return *pPlayer; }
  operator PlayerCharacter *() const { return pPlayer; }
};
extern PlayerCharacterPtr pPlayer_2;


extern ClothRefOwner *pLoadedReferenceCollection;

class ProcessLists {
public:
  char listData[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
  void UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer, float aInvThreadCount,
                      unsigned int &arClothInstanceCount, float &arCurrentClothTiming);
  void RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList);
};

// src: PC_PDB_2019 0x140f0c580
void ProcessLists::RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList) {
  MemoryContextScope context(0x73);
  BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > actorAndPoseBoundA(HighActorHandleArray.size);
  BSScrapArray<BSTTuple<Actor *, float> > actorAndDistSqrA(HighActorHandleArray.size);
  NiPoint3 cameraPos;
  PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, cameraPos, true);
  for (ActorHandle &hactor : HighActorHandleArray) {
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ActorHandle(hactor), spactor);
    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
    if (spactor && !spactor->IsDeleted() && spactor->eModelState == 2) {
      if (Actor_GetRagdollPenetrationUtil(spactor, spragdollPenUtil)) {
        if (spragdollPenUtil->bNeedsInit)
        {
          int igroup = spactor->GetCollisionFilter().GetSystemGroup();
          bhkRagdollPenetrationUtil *putil = spragdollPenUtil.pPointer;
          putil->Initialize(spactor->Get3D(), igroup);
        }

        spragdollPenUtil->Update();
      }
      AIProcess *pprocess = spactor->pCurrentProcess;
      if (pprocess) {
        if (pprocess->GetPoseBound())
          actorAndPoseBoundA.Add(BSTTuple<Actor *, bhkNPCollisionObject *>(spactor.m_pObject, pprocess->GetPoseBound()));
        if (spactor != TESObjectREFR_pPlayerRefr) {
          const BSTArray<BSClothExtraData *> *pclothCache = pprocess->GetClothExtraDataCache(*spactor);
          if (pclothCache && pclothCache->size > 0) {
            NiPoint3A offset;
            offset.x = cameraPos.x - spactor->location.x;
            offset.y = cameraPos.y - spactor->location.y;
            offset.z = cameraPos.z - spactor->location.z;
            actorAndDistSqrA.Add(BSTTuple<Actor *, float>(spactor.m_pObject, offset.SqrLength()));
          }
        }
      }
      if (spactor->actorState.GetKnockState())
        ProcessListJobs_AddRagdollVelocityUpdateJob(arJobList, spactor->Get3D(false));
    }
  }
  if (pPlayer_2->actorState.GetKnockState())
    ProcessListJobs_AddRagdollVelocityUpdateJob(arJobList, pPlayer_2->Get3D(false));
  ClothRefVisitor visitor = {&cameraPos, &actorAndDistSqrA};
  pLoadedReferenceCollection->clothRefs.ForEach(visitor);
  ArrayQuickSort(actorAndDistSqrA, ActorScoreFunctor());
  unsigned int uiclothActorCount = 0;
  float currentClothTiming = 0.0f;
  float invThreadCount = 1.0f / static_cast<float>(JobListManager_QNumJobListManagerThreads());
  for (BSTTuple<Actor *, float> &actorAndDistSqr : actorAndDistSqrA)
    UpdateClothLOD(*actorAndDistSqr.first, actorAndDistSqr.second, invThreadCount, uiclothActorCount,
                   currentClothTiming);
  AIProcess *pplayerProcess = pPlayer_2->GetCurrentProcess();
  if (pplayerProcess) {
    hclBSWorld *pclothWorld = 0;
    TESObjectCELL *pcell = pPlayer_2->pParentCell;
    if (pcell) {
      bhkWorld *pworld = TESObjectCELL_GetbhkWorld(pcell);
      if (pworld)
        pclothWorld = pworld->pClothWorld;
    }
    const BSTArray<BSClothExtraData *> *pclothCache = pplayerProcess->GetClothExtraDataCache(*pPlayer_2);
    if (pclothCache) {
      for (BSClothExtraData *pcloth : *pclothCache)
        pcloth->SetWorld(pclothWorld);
    }
  }
  if (!pPlayer_2->IsDeleted() && pPlayer_2->GetCurrentProcess() && pPlayer_2->GetCurrentProcess()->GetPoseBound())
    actorAndPoseBoundA.Add(
        BSTTuple<Actor *, bhkNPCollisionObject *>(pPlayer_2, pPlayer_2->GetCurrentProcess()->GetPoseBound()));
  UpdatePoseBounds(actorAndPoseBoundA);
}
}   // namespace ns_ProcessLists_RunActorPrePhysicsUpdates
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f0d000  game/ai/ProcessLists.cpp:1368
namespace ns_ProcessLists_UpdateActorTransformWithFootIKResults {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: modding-community layout (NiAVObject: the 64-bit object flags at 108)
class NiAVObject
{
public:
    virtual ~NiAVObject();                  // 00

    uint64_t unk008;                        // 008
    uint64_t m_kName_pData;                        // 010
    uint64_t m_spControllers_m_pObject;                        // 018
    uint64_t pExtra;                        // 020
    uint64_t m_pkParent;                        // 028
    uint64_t unk030;                        // 030
    uint64_t unk038;                        // 038
    uint64_t unk040;                        // 040
    uint64_t unk048;                        // 048
    uint64_t unk050;                        // 050
    uint64_t unk058;                        // 058
    uint64_t unk060;                        // 060
    uint64_t unk068;                        // 068
    uint64_t unk070;                        // 070
    uint64_t unk078;                        // 078
    uint64_t unk080;                        // 080
    uint64_t unk088;                        // 088
    uint64_t unk090;                        // 090
    uint64_t unk098;                        // 098
    uint64_t unk0a0;                        // 0a0
    uint64_t unk0a8;                        // 0a8
    uint64_t unk0b0;                        // 0b0
    uint64_t unk0b8;                        // 0b8
    uint64_t unk0c0;                        // 0c0
    uint64_t unk0c8;                        // 0c8
    uint64_t unk0d0;                        // 0d0
    uint64_t unk0d8;                        // 0d8
    uint64_t unk0e0;                        // 0e0
    uint64_t unk0e8;                        // 0e8
    uint64_t unk0f0;                        // 0f0
    uint64_t unk0f8;                        // 0f8
    uint64_t m_spCollisionObject_m_pObject;                        // 100
    uint64_t uiFlags;                       // 108
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; the virtual functions of the reference and the actor that are used
// here sit in slots 8C and D0 of the shared table)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk32();
    virtual void Unk33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void Unk4C(); virtual void Unk4D(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl();
    virtual void AddWornItem(); virtual void Unk70(); virtual void Unk71(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode();
    virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void Unk8B();
    // src: reasoned name (the loaded 3D of the reference, or none)
    virtual NiAVObject* GetCurrent3D() const;  // 8C
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel(); virtual void GetVisualsRace();
    virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
    virtual void UnkA1(); virtual void UnkA2(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon();
    virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference();
    virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4();
    virtual void UnkB5(); virtual void UnkB6(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell();
    virtual void SetParentCell(); virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading(); virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect(); virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick(); virtual void Update();
    // src: reasoned name (moves the actor to where the foot IK left it, over the given time)
    virtual void UpdateTransformFromFootIK(float afTime);  // D0

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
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
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    ExtraDataList* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};


// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate(); virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation();
    virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    // src: reasoned name (nonzero while the movement of the actor is driven from outside its animation)
    virtual int IsMovementControlled() const;  // 24

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ShouldBeRagdolled() const;  // src: PC_PDB_2019 0x140d8a160
};

// src: PC_PDB_2019 (FootIKUtils)
namespace FootIKUtils
{
    // src: PC_PDB_2019 0x140fa1100
    bool ApplyFootIKErrorFeedback(Actor& arActor);
}

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void UpdateActorTransformWithFootIKResults();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0d000
// Applies the foot IK results to the transform of every high process actor.
void ProcessLists::UpdateActorTransformWithFootIKResults()
{
    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle; skip handles whose actor no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the code longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            bool bRagdolled = spactor->ShouldBeRagdolled();

            // Feed the foot IK error back into the actor when its 3D is loaded and not flagged, its movement is
            // not controlled from outside and it is not a ragdoll.
            // Q14: the flag is tested as a byte of the shifted flags; masking the 64-bit flags with the bit
            // directly compiles to a longer test.
            if (spactor->GetCurrent3D() && ((uint8_t)(spactor->GetCurrent3D()->uiFlags >> 39) & 1) == 0
                && !spactor->IsMovementControlled() && !bRagdolled)
                FootIKUtils::ApplyFootIKErrorFeedback(*spactor);

            // Move the actor to its updated transform.
            spactor->UpdateTransformFromFootIK(0.0f);
        }
    }
}
}   // namespace ns_ProcessLists_UpdateActorTransformWithFootIKResults

// @f4 0x140f0d120  game/ai/ProcessLists.cpp:6625
namespace ns_ProcessLists_FixupCollisionForLandedFlyingActors {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An actor.  src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

namespace ActorUtils {
bool FixupCollisionForLandedFlyingActor(Actor& arActor);
}


// A position in a BSTArray of actor handles.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apItem) : pItem(apItem) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*& Get() { return pItem; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *pItem; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& arOther) const { return pItem != arOther.pItem; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pItem;
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pFirst = nullptr;
        if (size) {
            pFirst = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data);
        }
        return Unknown_Iterator(pFirst);
    }
    Unknown_Iterator end()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pLast;
        if (size == 0) {
            pLast = nullptr;
        } else {
            pLast = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data) + size;
        }
        return Unknown_Iterator(pLast);
    }
};




struct PositionPlayerEvent;



template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};


// The lists of actors by process level.  src: PC_PDB_2019 ProcessLists (layout)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void FixupCollisionForLandedFlyingActors();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown_HandleArray HighActorHandleArray;
};

// Fixes the collision of every high-process actor that has landed from flight.
// src: PC_PDB_2019 0x140f0d120
void ProcessLists::FixupCollisionForLandedFlyingActors()
{
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            ActorUtils::FixupCollisionForLandedFlyingActor(*spactor);
        }
    }
}
}   // namespace ns_ProcessLists_FixupCollisionForLandedFlyingActors

// @f4 0x140f0d2d0  game/ai/ProcessLists.cpp:4212
namespace ns_ProcessLists_FindOwnerSellsObject {
class TESBoundObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes; only the members up to the base object are needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047f770
    bool IsAnOwner(const Actor* apActor, bool abUseCrimeFaction, bool abIgnoreFollowerRelations) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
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
    // src: PC_PDB_2019 (pParentCell at b8, then the OBJ_REFR data: rotation at c0, position at d0, base object at e0)
    TESObjectCELL* pParentCell;                      // b8
    float fRotationX, fRotationY, fRotationZ, fRotationW;   // c0
    float fPositionX, fPositionY, fPositionZ, fPositionW;   // d0
    TESBoundObject* pObjectReference;       // e0
};

// src: RTTI (Actor: TESObjectREFR at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d7ee00
    bool CalculateSellsBuysObject(TESBoundObject* apObject, bool abA, bool abB, bool abC, bool abD);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: reasoned name (the null handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    BSPointerHandle<Actor> FindOwnerSellsObject(TESObjectREFR* pRef);

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0d2d0
// Finds a high process actor that owns the reference and sells or buys its base object, or the null handle.
BSPointerHandle<Actor> ProcessLists::FindOwnerSellsObject(TESObjectREFR* pRef)
{
    BSPointerHandle<Actor> hResult = BSUntypedPointerHandle_21_5_hNull;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle; skip handles whose actor no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the code longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            // The first actor that owns the reference and trades in its base object is the answer.
            if (pRef->IsAnOwner(spactor, true, false)
                && spactor->CalculateSellsBuysObject(pRef->pObjectReference, false, false, false, false))
            {
                hResult = hactor;
                break;
            }
        }
    }
    return hResult;
}
}   // namespace ns_ProcessLists_FindOwnerSellsObject

// @f4 0x140f0d960  game/ai/ProcessLists.cpp:4520
namespace ns_ProcessLists_RemoveTempEffectsForCell {


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

typedef BSTArray<NiPointer<BSTempEffect> > TempEffectArray;

struct CellEffectPredicate {
    explicit CellEffectPredicate(const TESObjectCELL* const& targetCell) : cell(targetCell) {}
    const TESObjectCELL* const& cell;
};

extern "C" void BSTArray_ConditionalRemove_lambda_d8d3e44b(TempEffectArray* effects, const CellEffectPredicate& predicate, bool deferShrink);
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                              unsigned int currentCapacity, unsigned int requestedCapacity, unsigned int itemSize);

class BGSDecalManager {
public:
    void RemoveAllDecalsFromCell(const TESObjectCELL* cell);
};

extern "C" BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

class ProcessLists {
public:
    void RemoveTempEffectsForCell(const TESObjectCELL* cell);

private:
    unsigned char actorLists[0xf8];
    TempEffectArray tempEffects;
    BSSpinLock tempEffectsLock;
    TempEffectArray secondaryTempEffects;
    BSSpinLock secondaryTempEffectsLock;
};

inline void ShrinkTempEffects(TempEffectArray& effects)
{
    if (effects.capacity >= effects.size * 2) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&effects);
        BSTArrayBase_SetAllocSize(&effects, allocator, effects.capacity, effects.size, sizeof(NiPointer<BSTempEffect>));
    }
}

inline void TransferTempEffectsLock(BSAutoLock<BSSpinLock>& heldLock, BSAutoLock<BSSpinLock>&& nextLock)
{
    if (nextLock.pLock != heldLock.pLock)
        std::swap(heldLock.pLock, nextLock.pLock);
}

// src: PC_PDB_2019 0x140f0d960
void ProcessLists::RemoveTempEffectsForCell(const TESObjectCELL* apCell)
{
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->RemoveAllDecalsFromCell(apCell);
    const TESObjectCELL* const removeTest = apCell;
    BSAutoLock<BSSpinLock> lock(tempEffectsLock);
    BSTArray_ConditionalRemove_lambda_d8d3e44b(&tempEffects, CellEffectPredicate(removeTest), true);
    ShrinkTempEffects(tempEffects);

    TransferTempEffectsLock(lock, BSAutoLock<BSSpinLock>(secondaryTempEffectsLock));

    BSTArray_ConditionalRemove_lambda_d8d3e44b(&secondaryTempEffects, CellEffectPredicate(removeTest), true);
    ShrinkTempEffects(secondaryTempEffects);
}
}   // namespace ns_ProcessLists_RemoveTempEffectsForCell

// @f4 0x140f0dfa0  game/ai/ProcessLists.cpp:4611
namespace ns_ProcessLists_KillInterfaceTempEffects {
class NiRefObject {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

struct NiPointer {
    ~NiPointer()
    {
        NiRefObject* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    NiRefObject* ptr;
};

struct PointerArray {
    void Free()
    {
        NiPointer* items = static_cast<NiPointer*>(allocator.data);
        if (items) {
            const uint32_t size = count.size;
            if (size) {
                size_t n = size;
                do {
                    items->~NiPointer();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase count;                // +0x10
};

class ProcessLists {
public:
    void KillInterfaceTempEffects();


    uint8_t unk000[0x138];
    PointerArray interfaceTempEffects;   // +0x138
    BSSpinLock tempEffectsLock;        // +0x150
};

// src: PC_PDB_2019 0x140f0dfa0
// Releases every interface temporary effect and frees the list, under its lock.
void ProcessLists::KillInterfaceTempEffects()
{
    BSAutoLock<BSSpinLock> guard(tempEffectsLock);
    interfaceTempEffects.Free();
}
}   // namespace ns_ProcessLists_KillInterfaceTempEffects

// @f4 0x140f0e060  game/ai/ProcessLists.cpp:4718
namespace ns_ProcessLists_FinishShaderEffect {
extern const NiRTTI ShaderReferenceEffect_ms_RTTI;


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;

    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle GetHandle() const { return handle; }

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};



class ReferenceEffect : public BSTempEffect {
public:
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target;
    BSPointerHandle<TESObjectREFR> aimAtTarget;
    bool finished;
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
    uint8_t shaderEffectData[0xA8];
    TESEffectShader* effectShader;
};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size);
    }
};

class ProcessLists {
public:
    void FinishShaderEffect(TESObjectREFR* target, TESEffectShader* shader);

private:
    uint8_t processLists[0x118];
    BSTArray<NiPointer<BSTempEffect> > tempEffects;
    BSSpinLock tempEffectsLock;
};

// src: PC_PDB_2019 0x140f0e060
void ProcessLists::FinishShaderEffect(TESObjectREFR* apEffectTarget, TESEffectShader* apShader) {
    BSAutoLock<BSSpinLock> lock(tempEffectsLock);
    auto&& entry = tempEffects.begin();
    const auto end = tempEffects.end();
    for (; entry != end; ++entry) {
        if ((*entry).get() && (*entry).get()->GetRTTI() == &ShaderReferenceEffect_ms_RTTI) {
            ShaderReferenceEffect* effect = static_cast<ShaderReferenceEffect*>((*entry).get());
            const auto effectTarget = effect->target.GetHandle();
            if (effectTarget == apEffectTarget->GetHandle().GetHandle() && effect->effectShader == apShader) {
                effect->finished = true;
            }
        }
    }
}
}   // namespace ns_ProcessLists_FinishShaderEffect

// @f4 0x140f0e180  game/ai/ProcessLists.cpp:4737
namespace ns_ProcessLists_FinishModelEffect {
extern const NiRTTI ModelReferenceEffect_ms_RTTI;

class BGSArtObject;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;

    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle GetHandle() const { return handle; }

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};



class ReferenceEffect : public BSTempEffect {
public:
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target;
    BSPointerHandle<TESObjectREFR> aimAtTarget;
    bool finished;
};

class ModelReferenceEffect : public ReferenceEffect {
public:
    uint8_t modelEffectData[0x70];
    BGSArtObject* artObject;
};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size);
    }
};

class ProcessLists {
public:
    void FinishModelEffect(TESObjectREFR* target, BGSArtObject* artObject);

private:
    uint8_t processLists[0x118];
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

// src: PC_PDB_2019 0x140f0e180
void ProcessLists::FinishModelEffect(TESObjectREFR* apEffectTarget, BGSArtObject* apArt) {
    BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
    auto&& entry = MagicEffectA.begin();
    const auto end = MagicEffectA.end();
    for (; entry != end; ++entry) {
        if ((*entry).get() && (*entry).get()->GetRTTI() == &ModelReferenceEffect_ms_RTTI) {
            ModelReferenceEffect* effect = static_cast<ModelReferenceEffect*>((*entry).get());
            const auto effectTarget = effect->target.GetHandle();
            if (effectTarget == apEffectTarget->GetHandle().GetHandle() && effect->artObject == apArt) {
                effect->finished = true;
            }
        }
    }
}
}   // namespace ns_ProcessLists_FinishModelEffect

// @f4 0x140f0e660  game/ai/ProcessLists.cpp:4844
namespace ns_ProcessLists_StopAllActorsInDialog {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    // Q14: the handle has no constructor; a default constructor that zeroes it adds a second zero store of the
    // loop's handle in front of the loop.
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// none of them is used here; each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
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
};

// src: RTTI (Actor: TESObjectREFR at 0; its members are not used here)
// src: modding-community layout (its own virtual functions continue the primary virtual table from slot c0)
class Actor : public TESObjectREFR
{
public:
    virtual void Virtualc0(); virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3();
    virtual void Virtualc4(); virtual void Virtualc5(); virtual void Virtualc6(); virtual void Virtualc7();
    virtual void Virtualc8(); virtual void Virtualc9(); virtual void Virtualca(); virtual void Virtualcb();
    virtual void Virtualcc(); virtual void Virtualcd(); virtual void Virtualce(); virtual void Virtualcf();
    virtual void Virtuald0(); virtual void Virtuald1(); virtual void Virtuald2(); virtual void Virtuald3();
    virtual void Virtuald4(); virtual void Virtuald5(); virtual void Virtuald6(); virtual void Virtuald7();
    virtual void Virtuald8(); virtual void Virtuald9(); virtual void Virtualda(); virtual void Virtualdb();
    virtual void Virtualdc(); virtual void Virtualdd(); virtual void Virtualde(); virtual void Virtualdf();
    virtual void Virtuale0(); virtual void Virtuale1(); virtual void Virtuale2(); virtual void Virtuale3();
    virtual void Virtuale4(); virtual void Virtuale5(); virtual void Virtuale6(); virtual void Virtuale7();
    virtual void Virtuale8(); virtual void Virtuale9(); virtual void Virtualea(); virtual void Virtualeb();
    virtual void Virtualec(); virtual void Virtualed(); virtual void Virtualee(); virtual void Virtualef();
    virtual void Virtualf0(); virtual void Virtualf1(); virtual void Virtualf2(); virtual void Virtualf3();
    virtual void Virtualf4(); virtual void Virtualf5();
    // src: reasoned name (virtual slot f6; called here to end the dialogue the actor is in)
    virtual void Virtualf6();

    // src: PC_PDB_2019 0x140da8e80
    bool IsinDialogue();
    // src: PC_PDB_2019 0x140d7f650
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (Actor), 0x14000ab60 (TESObjectREFR)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
    // src: PC_PDB_2019 0x14000ac90 (TESObjectREFR)
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: the holder keeps the smart pointer as a member; deriving it from NiPointer keeps the actor in a register
// across the release of the target, where the game reloads it.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle and holds it while the expression is evaluated)
class ScopedRefLookup : public NiPointer<TESObjectREFR>
{
public:
    explicit ScopedRefLookup(const BSPointerHandle<TESObjectREFR>& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~ScopedRefLookup()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

typedef BSTArray<BSPointerHandle<Actor> > ActorHandleArray;

// src: PC_PDB_2019 (the player character)
extern TESObjectREFR* pPlayer_2;

// src: reasoned name (the player character as a reference)
inline TESObjectREFR* GetPlayerRef() { return pPlayer_2; }

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void StopAllActorsInDialog();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    ActorHandleArray HighActorHandleArray;              // 40
};

// src: PC_PDB_2019 0x140f0e660
// Ends the dialogue of every high process actor that is talking to someone other than the player.
void ProcessLists::StopAllActorsInDialog()
{
    BSPointerHandle<Actor> hactor;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the releases.
        const ActorHandleArray::iterator& itCurrent = it;
        hactor = *itCurrent;

        // Look the actor up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the actor on the stack and reloads it after every call.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));

        // An actor in dialogue whose current target is not the player stops talking.
        // Q14: the target is compared through the smart pointer's operator!= and the player getter; the built-in
        // comparison or the global read directly reads the player after the target lookup instead of before it.
        if (spactor && spactor->IsinDialogue() && ScopedRefLookup(spactor->GetCurrentTarget()) != GetPlayerRef())
            spactor->Virtualf6();
    }
}
}   // namespace ns_ProcessLists_StopAllActorsInDialog

// @f4 0x140f0e7c0  game/ai/ProcessLists.cpp:5279
namespace ns_ProcessLists_InitActorLeveledItems {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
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
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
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
    ExtraDataList* spExtraList;             // 100
    uint64_t unk108;                        // 108

    // src: PC_PDB_2019 0x14040ec60
    bool GetRefRespawns() const;

};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0; only the member written here is named, the others carry their
// offsets)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168;
    uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
    uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8;
    uint64_t pSinksA_pBuffer; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228;
    uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288;
    uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
    uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8;
    uint64_t pEditorLocForm; uint64_t unk2f8; uint64_t unk300; uint64_t unk308;
    uint64_t pSpeakingAnimArchType; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t pVendorFaction; uint64_t unk338; uint64_t unk340; uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer; uint64_t unk358; uint64_t unk360; uint64_t unk368;
    uint64_t pExclusiveBranch; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8;
    uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8;
    uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8;
    uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408;
    uint64_t pSelectedPower; uint64_t unk418; uint64_t unk420; uint64_t unk428;
    uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
    uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468;
    uint64_t unk470;
    // src: reasoned name (the day the actor's leveled items were last set up; -1 makes them set up again)
    uint32_t uiLeveledItemsInitDay;         // 478

    // src: PC_PDB_2019 0x140da8700
    bool ShouldReset(uint32_t auiDays, bool abCheckDetach) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (PROCESS_TYPE; the names of its values are reasoned from the arrays they select)
enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

typedef BSTArray<BSPointerHandle<Actor> > ActorHandleArray;

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void InitActorLeveledItems();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    ActorHandleArray HighActorHandleArray;              // 40
    ActorHandleArray LowActorHandleArray;               // 58
    ActorHandleArray MiddleHighActorHandleArray;        // 70
    ActorHandleArray MiddleLowActorHandleArray;         // 88
};

// src: PC_PDB_2019 0x140f0e7c0
// Makes the middle low and low process actors that are due for a reset set up their leveled items again.
void ProcessLists::InitActorLeveledItems()
{
    // Q14: the array pointer is declared once outside the loop and the level is counted up right after the
    // switch; a for loop with the pointer set inside it moves the count to the end of the pass and drops the
    // alignment of the inner loop, and a pointer declared per pass gives other registers their roles.
    ActorHandleArray* pArray = 0;
    int i = PROCESS_TYPE_MIDDLE_LOW;
    while (i < PROCESS_TYPE_COUNT)
    {
        // The handle array of this process level.
        switch (i)
        {
        case PROCESS_TYPE_MIDDLE_LOW:
            pArray = &MiddleLowActorHandleArray;
            break;
        case PROCESS_TYPE_LOW:
            pArray = &LowActorHandleArray;
            break;
        }
        ++i;
        if (!pArray)
            continue;

        // Walk the handles of the actors at this level.
        for (auto it = pArray->GetFirst(), itEnd = pArray->GetPastLast(); it != itEnd; ++it)
        {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const ActorHandleArray::iterator& itCurrent = it;
            BSPointerHandle<Actor> hActor = *itCurrent;

            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hActor));
            if (spactor)
            {
                // A living actor that respawns and is due for a reset gets its leveled items set up again.
                if (!spactor->IsDead(false) && spactor->GetRefRespawns() && spactor->ShouldReset(0xffffffff, true)
                    && spactor->uiLeveledItemsInitDay != 0)
                    spactor->uiLeveledItemsInitDay = 0xffffffff;
            }
        }
    }
}
}   // namespace ns_ProcessLists_InitActorLeveledItems

// @f4 0x140f0e900  game/ai/ProcessLists.cpp:5313
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_AreHostileActorsNear {
#define BSTARRAY_SPECIAL_MEMBERS
class Actor;
class TESObjectREFR;
inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit) {
  return ((auiFlags >> auiBit) & 1) != 0;
}

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    T *old = m_pObject;
    if (old != arOther.m_pObject) {
      if (arOther.m_pObject)
        arOther.m_pObject->IncRefCount();
      m_pObject = arOther.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  explicit BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

class AIProcess {
public:
  ActorHandle GetCommandingActor() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool GetInterior() const;
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
};
struct ActorMethods {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
};
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x100];
  unsigned movementBits : 14;
  unsigned flyState : 3;
  char actorData[0x1cc];
  AIProcess *pCurrentProcess;
  bool IsDead(bool notEssential) const {
    return (*reinterpret_cast<const ActorMethods *const *>(this))
        ->IsDead(this, notEssential);
  }
  bool IsInCombatWithActor(Actor *) const;
  bool GetShouldAttackActor(Actor *, char);
};
extern Actor *pPlayer_2;
extern float fHostileActorInteriorDistance_uValue_str, fHostileActorExteriorDistance_uValue_str, fHostileFlyingActorExteriorDistance_uValue_str;
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void Add(const T &item) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                         capacity, sizeof(T));
    if (index != UINT_MAX)
      new (static_cast<T *>(data) + index) T(item);
  }
};
class ProcessLists {
public:
  char processState[64];
  BSTArray<ActorHandle> HighActorHandleArray;
  bool AreHostileActorsNear(BSScrapArray<ActorHandle> *);
};
// src: PC_PDB_2019 0x140f0e900
bool ProcessLists::AreHostileActorsNear(
    BSScrapArray<ActorHandle> *apHostileActorArray) {
  float distance = pPlayer_2->GetInterior() ? fHostileActorInteriorDistance_uValue_str : fHostileActorExteriorDistance_uValue_str;
  float nearSquared = distance * distance;
  float flyingSquared = fHostileFlyingActorExteriorDistance_uValue_str * fHostileFlyingActorExteriorDistance_uValue_str;
  bool found = false;
  for (ActorHandle hActor : HighActorHandleArray) {
    NiPointer<Actor> spactor;
    ActorManager::GetSmartPointer(hActor, spactor);
    if (spactor && spactor != pPlayer_2 && !spactor->IsDead(false) &&
        !IsBitSet(spactor->iFormFlags, 11)) {
      if (spactor->pCurrentProcess) {
        BSPointerHandleSmartPointer<Actor> spcommanding(
            spactor->pCurrentProcess->GetCommandingActor());
        if (spcommanding)
          spactor = spcommanding;
      }
      float distSq = pPlayer_2->GetDistanceSqFromReference(spactor, false,
                                                               false, true);
      if (!(distSq > nearSquared) ||
          (spactor->flyState && spactor->flyState != 5 &&
           !(distSq > flyingSquared))) {
        if (spactor->IsInCombatWithActor(pPlayer_2) ||
            spactor->GetShouldAttackActor(pPlayer_2, -1)) {
          found = true;
          if (apHostileActorArray)
            apHostileActorArray->Add(hActor);
        }
      }
    }
  }
  return found;
}
}   // namespace ns_ProcessLists_AreHostileActorsNear
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f0ec80  game/ai/ProcessLists.cpp:5690
namespace ns_ProcessLists_UnloadAllActorPermanentMagic {
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    unsigned int uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFormBase
{
public:
    virtual ~TESFormBase();
    char pad[0x18];
};

class Actor : public TESFormBase, public BSHandleRefObject
{
public:
    void UnloadPermanentMagic() throw();
};
extern Actor* pPlayer_2;

template <class T> class NiPointer
{
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (apObject != pOld) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw();
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw();
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw()
{
    const unsigned int iBits = h.h;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        out = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (out.m_pObject->uiRefCount >> 11) != iIndex) {
            h.h = 0;
            out = 0;
        }
    } else {
        out = 0;
    }
    return out.m_pObject != 0;
}

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw()
{
    const unsigned int iBits = h.h;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        out = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (out.m_pObject->uiRefCount >> 11) != iIndex)
            out = 0;
    } else {
        out = 0;
    }
    return out.m_pObject != 0;
}


class IteratorBase { public: ~IteratorBase() throw() {} };
class HandleIterator : public IteratorBase {
public:
    ActorHandle* p;
    HandleIterator(ActorHandle* ap) : p(ap) {}
    ActorHandle& operator*() const { return *p; }
    HandleIterator& operator++() { ++p; return *this; }
    bool operator!=(const HandleIterator& o) const { return p != o.p; }
};

class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    HandleIterator begin() { ActorHandle* first = 0; if (size) first = (ActorHandle*)data; return HandleIterator(first); }
    HandleIterator end() { ActorHandle* last; if (!size) last = 0; else last = (ActorHandle*)data + size; return HandleIterator(last); }
};

class ProcessLists {
public:
    void UnloadAllActorPermanentMagic();
    char pad[0x40];
    ActorHandleArray HighActorHandleArray;
    char pad2[0x70 - 0x58];
    ActorHandleArray MiddleHighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0ec80
void ProcessLists::UnloadAllActorPermanentMagic()
{
    for (ActorHandle& h : HighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor.m_pObject)
            spactor.m_pObject->UnloadPermanentMagic();
    }
    for (ActorHandle& h : MiddleHighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor.m_pObject)
            spactor.m_pObject->UnloadPermanentMagic();
    }
    if (pPlayer_2)
        pPlayer_2->UnloadPermanentMagic();
}
}   // namespace ns_ProcessLists_UnloadAllActorPermanentMagic

// @f4 0x140f0edf0  game/ai/ProcessLists.cpp:2508
namespace ns_ProcessLists_ProcessHighActorsForFastTravel {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};
class Actor;
class TESWorldSpace;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class AIProcess {
public:
  char processData[0x48];
  float fLastUpdateHour;
};
struct ActorMethods {
  void *before[254];
  bool (*slot254)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb8 - 0x30];
  TESObjectCELL* parentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0xc0];
  AIProcess *currentProcess;
};
inline bool IsBitSet(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}

extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern Actor *pPlayer_2;
extern unsigned hPlayer_2;
extern float Calendar_GetHour(Calendar const *self);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool Actor_IsEscortingPlayer(Actor *self);
extern bool Actor_IsFollowing_2(Actor *self, Actor *apLeader);
extern void Actor_Process(Actor *self, float afDelta);

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class ProcessLists {
  char listState[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
public:
  void ProcessHighActorsForFastTravel();
};

// src: PC_PDB_2019 0x140f0edf0
void ProcessLists::ProcessHighActorsForFastTravel() {
  for (ActorHandle hactor : HighActorHandleArray) {
    if (hactor.value != hPlayer_2) {
      NiPointer<Actor> spactor;
      ActorManager::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor.ptr;
      if (actor) {
        if (!IsBitSet(actor->flags, 21) &&
            (actor->parentCell || TESObjectREFR_GetWorldSpace(actor)) &&
            actor->currentProcess && !IsBitSet(actor->flags, 5) &&
            !IsBitSet(actor->flags, 11) &&
            !(*reinterpret_cast<ActorMethods **>(actor))->slot254(actor)) {
          float fLast = actor->currentProcess->fLastUpdateHour;
          float fHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
          float fDelta = fHour - fLast;
          if (!(fHour >= fLast))
            fDelta = fHour + 24.0f - fLast;
          if (!(fDelta >= 0.05))
            fDelta = 0;
          if (!Actor_IsEscortingPlayer(actor) && !Actor_IsFollowing_2(actor, pPlayer_2))
            Actor_Process(actor, fDelta);
        }
      }
    }
  }
}
}   // namespace ns_ProcessLists_ProcessHighActorsForFastTravel

// @f4 0x140f0efd0  game/ai/ProcessLists.cpp:5956
namespace ns_ProcessLists_RemoveDetectionEventsOnActors {
// src: PC_PDB_2019 0x140f0efd0
// Walks HighActorHandleArray and clears each actor's detection event.


class TESForm {
public:
	virtual ~TESForm();
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};


class Actor : public TESObjectREFR {
public:
	char _pad_actor[0x300 - 0x30];
	AIProcess* pCurrentProcess;
};

static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess");

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	BSTArrayIterator<T> end()
	{
		T* last;
		if (!size) {
			last = 0;
		} else {
			last = static_cast<T*>(data) + size;
		}
		return BSTArrayIterator<T>(last);
	}
};

class ProcessLists {
public:
	char _pad[0x40];
	BSTArray<unsigned int> HighActorHandleArray;

	void RemoveDetectionEventsOnActors();
};

static_assert(offsetof(ProcessLists, HighActorHandleArray) == 0x40, "HighActorHandleArray");

void ProcessLists::RemoveDetectionEventsOnActors()
{
	for (unsigned int& bits : HighActorHandleArray) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			pActor->pCurrentProcess->RemoveDetectionEvent();

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace ns_ProcessLists_RemoveDetectionEventsOnActors

// @f4 0x140f0f190  game/ai/ProcessLists.cpp:5880
namespace ns_ProcessLists_RequestHighestDetectionLevelAgainstActor {
class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return this->uiHandle == arOther.uiHandle; }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteSelf();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }

    long uiRefCount;
    unsigned int uiUnknown0C;   // meaning unknown
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();

    TESFileArray* pSourceFiles;      // +0x08 TESFileContainer
    unsigned int iFormFlags; // +0x10
    unsigned int iFormID;    // +0x14
    uint16_t sInGameFormFlags;  // +0x18
    uint8_t cFormType;          // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

template <class T, class Owner>
class NiTFlags
{
public:
    T m_uFlags;   // name is a guess
};

class DetectionState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint32_t uiUnknown48;   // meaning unknown
    short sDetectionLevel;     // +0x4c, name is a guess
    short sAltDetectionLevel;  // +0x4e, name is a guess
    unsigned int uiFlags;      // +0x50, name is a guess
};

enum DETECTION_PRIORITY
{
    kDetectionPriorityHighest = 3   // src: reasoned
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);

    unsigned char unknownA[0x2d0 - 0x30];
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2d0
    unsigned char unknownB[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;               // +0x300
    unsigned char unknownC[0x43c - 0x308];
    unsigned int uiFlags;                     // +0x43c
};


template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    T* data;              // +0x00
    unsigned int capacity; // +0x08
    unsigned int uiPad0C;   // padding of the allocator
    unsigned int size;     // +0x10
};

class ProcessLists
{
public:
    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aruiLOSCount);

    uint64_t uiUnknown00;              // BSTEventSink<PositionPlayerEvent> vtable
    uint64_t uiUnknown08;              // BSTSingletonSDM base
    uint64_t MovementSyncSema;         // +0x10 BSSemaphore
    float fCrimeUpdateTimer;           // +0x18
    float fRemoveExcessDeadTimer;      // +0x1c
    int iNumberHighActors;             // +0x20
    int iNumberFullyEnabledHighActors; // +0x24
    int iCrimeNumber;                  // +0x28
    BSPointerHandle<Actor> hStatdetect; // +0x2c
    bool bRunDetection;                // +0x30
    bool bShowDetectionStats;          // +0x31
    bool bProcessHigh;                 // +0x32
    bool bProcessLow;                  // +0x33
    bool bProcessMHigh;                // +0x34
    bool bProcessMLow;                 // +0x35
    bool bProcessSche;                 // +0x36
    bool bShowSubtitle;                // +0x37
    bool bUpdatingLowList;             // +0x38
    float fSecondsPassedNoProcess;     // +0x3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // +0x40
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern Actor* TESObjectREFR_pPlayerRefr;                    // the player
extern BSPointerHandle<Actor> hPlayer_2;    // the player handle
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;

// src: PC_PDB_2019 0x140f0f190
int ProcessLists::RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aruiLOSCount)
{
    aruiLOSCount = 0;
    int iHighestLevel = -1000;
    int iLevel = -1000;
    const BSPointerHandle<Actor> hStart = BSUntypedPointerHandle_21_5_hNull;
    NiPointer<Actor> sphighactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hStart, sphighactor);

    BSTArray<BSPointerHandle<Actor> >::iterator it(0);
    BSTArray<BSPointerHandle<Actor> >::iterator end(0);
    for (it = HighActorHandleArray.begin(), end = HighActorHandleArray.end(); it != end; ++it)
    {
        BSPointerHandle<Actor> hactor = *it;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* pActor = spactor.m_pObject;
        if (pActor && !pActor->IsDead(false))
        {
            const bool bFlag9 = (pActor->m_uFlags.m_uFlags >> 9) & 1;
            const bool bFormFlag21 = (pActor->iFormFlags >> 21) & 1;
            const bool bFlag1 = (pActor->m_uFlags.m_uFlags >> 1) & 1;
            if (!bFlag9 && !bFormFlag21 && bFlag1 && pActor->pCurrentProcess)
            {
                if (apActor == TESObjectREFR_pPlayerRefr)
                {
                    const bool bMoreFlag26 = (pActor->uiFlags >> 26) & 1;
                    const bool bFlag26 = (pActor->m_uFlags.m_uFlags >> 26) & 1;
                    const bool bMoreFlag16 = (pActor->uiFlags >> 16) & 1;
                    if (bMoreFlag26 || bFlag26 || (bMoreFlag16 && pActor->GetCommandingActor() == hPlayer_2))
                        continue;
                }
                DetectionState* pState = pActor->RequestDetectionState(apActor, kDetectionPriorityHighest);
                if (pState)
                {
                    iLevel = pState->sDetectionLevel > pState->sAltDetectionLevel ? pState->sDetectionLevel : pState->sAltDetectionLevel;
                    const bool bLOS = (pState->uiFlags >> 3) & 1;
                    if (bLOS)
                        ++aruiLOSCount;
                    if (iLevel > iHighestLevel)
                    {
                        iHighestLevel = iLevel;
                        sphighactor = spactor;
                    }
                }
            }
        }
    }

    if (iLevel < 0 && sphighactor.m_pObject)
    {
        DetectionState* pState = sphighactor.m_pObject->RequestDetectionState(apActor, kDetectionPriorityHighest);
        int iDetection = pState->sDetectionLevel;
        int iAltDetection = pState->sAltDetectionLevel;
        if (iAltDetection > iDetection && fSneakSoundBaseValue.uValue.f >= static_cast<float>(iAltDetection))
            iHighestLevel = iDetection;
    }
    return iHighestLevel;
}
}   // namespace ns_ProcessLists_RequestHighestDetectionLevelAgainstActor

// @f4 0x140f0f4c0  game/ai/ProcessLists.cpp:5940
namespace ns_ProcessLists_NotifyActorLoaded {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class Actor;

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apPtr) : pPtr(apPtr) {}
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pPtr != arOther.pPtr; }

        const T* pPtr;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }
};




template <unsigned int IDBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
        : m_uiBits(BSUntypedPointerHandle_21_5_hNull)
    {
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiBits(arOther.m_uiBits)
    {
    }

    bool operator!=(const BSUntypedPointerHandle& arOther) const
    {
        return m_uiBits != arOther.m_uiBits;
    }

    uint32_t m_uiBits;
};


struct HandleTableEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <typename T, typename Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut)
{
    uint32_t uiBits = arHandle.m_uiBits;
    if (uiBits == 0)
    {
        arOut = 0;
        return false;
    }

    uint32_t uiIndex = uiBits & 0x1fffff;
    HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arOut = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiBits & 0x3e00000)
        && (static_cast<uint32_t>(arOut->m_uiRefCount) >> 11) == uiIndex)
        return true;

    arHandle.m_uiBits = 0;
    arOut = 0;
    return false;
}

class Actor : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    void NotifyActorLoaded(Actor* apActor);
};

class ProcessLists
{
public:
    void NotifyActorLoaded(Actor* apActor) const;

private:
    uint64_t pad00[8];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0f4c0
void ProcessLists::NotifyActorLoaded(Actor* apActor) const
{
    typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
    ActorHandle hLoadedActor = apActor ? ActorHandle(apActor->GetActorHandle()) : ActorHandle();

    for (ActorHandle hactor : HighActorHandleArray)
    {
        if (hactor != hLoadedActor)
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
            if (spactor)
            {
                spactor->NotifyActorLoaded(apActor);
            }
        }
    }
}
}   // namespace ns_ProcessLists_NotifyActorLoaded

// @f4 0x140f10200  game/ai/ProcessLists.cpp:5178
namespace ns_ProcessLists_FinishLoadTempEffects {
// src: PC_PDB_2019 0x140f10200

class BGSLoadGameBuffer;

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual bool GetLoaded();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};



template <class T>
class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(data); return iterator(p); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

typedef TempEffectArray<NiPointer<BSTempEffect> > TempEffectArrayT;

struct FinishLoadFunctor
{
    __forceinline FinishLoadFunctor(TempEffectArrayT::iterator& arIter) : rIter(arIter) {}
    __forceinline void operator()(BGSLoadGameBuffer* apLoadGameBuffer) const
    {
        if ((*rIter)->GetLoaded())
            (*rIter)->FinishLoadGame(apLoadGameBuffer);
    }
    TempEffectArrayT::iterator& rIter;
};

template <class L>
struct LockSwapper
{
    __forceinline LockSwapper(L& arA, L& arB) : rA(arA), rB(arB) {}
    __forceinline void operator()() const
    {
        if (rB.pLock != rA.pLock) {
            BSSpinLock* pOld = rA.pLock;
            rA.pLock = rB.pLock;
            rB.pLock = pOld;
        }
    }
    L& rA;
    L& rB;
};

class ProcessLists
{
public:
    void FinishLoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad00[0xf8];
    TempEffectArrayT GlobalTempEffectA;     // +0xf8
    BSSpinLock GlobalEffectsLock;           // +0x110
    TempEffectArrayT MagicEffectA;          // +0x118
    BSSpinLock MagicEffectsLock;            // +0x130
    TempEffectArrayT InterfaceEffectA;      // +0x138
    BSSpinLock InterfaceEffectsLock;        // +0x150
};

void ProcessLists::FinishLoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer* const pBuffer = apLoadGameBuffer;
    BSAutoLock<BSSpinLock> lock(GlobalEffectsLock);
    for (TempEffectArrayT::iterator it = GlobalTempEffectA.begin(), itEnd = GlobalTempEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
    {
        BSAutoLock<BSSpinLock> kNext(MagicEffectsLock);
        LockSwapper<BSAutoLock<BSSpinLock> > kSwap(lock, kNext);
        kSwap();
    }
    for (TempEffectArrayT::iterator it = MagicEffectA.begin(), itEnd = MagicEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
    {
        BSAutoLock<BSSpinLock> kNext(InterfaceEffectsLock);
        LockSwapper<BSAutoLock<BSSpinLock> > kSwap(lock, kNext);
        kSwap();
    }
    for (TempEffectArrayT::iterator it = InterfaceEffectA.begin(), itEnd = InterfaceEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
}
}   // namespace ns_ProcessLists_FinishLoadTempEffects

// @f4 0x140f10470  game/ai/ProcessLists.cpp:5194
namespace ns_ProcessLists_RevertTempEffects {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned attempts;
  SpinWait() : attempts(0) {}
  void Pause() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct LockGuard {
  BSSpinLock *lock;
  explicit LockGuard(BSSpinLock &target) : lock(&target) { lock->Lock(); }
  explicit LockGuard(BSSpinLock *target) : lock(target) {
    unsigned thread = GetCurrentThreadId();
    long *count = (long *)&target->lockCount;
    if (target->owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SpinWait wait;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        wait.Pause();
      }
      target->owningThread = thread;
      _mm_mfence();
    }
  }
  LockGuard &operator=(LockGuard &&rhs) {
    // Release the previous lock when the incoming guard goes out of scope.
    if (rhs.lock != lock) {
      std::swap(lock, rhs.lock);
    }
    return *this;
  }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};

class BSTempEffect : public NiRefObject {
public:
  void Detach() {
    // The effect adds Initialize, Attach and Detach after the object slots.
    struct Methods {
      void (*objectMethods[40])();
      void (*initialize)(BSTempEffect *);
      void (*attach)(BSTempEffect *);
      void (*detach)(BSTempEffect *);
    };
    (*reinterpret_cast<Methods **>(this))->detach(this);
  }
};
typedef NiPointer<BSTempEffect> EffectPointer;
struct TempEffectArray : BSTArray<EffectPointer, BSTArrayHeapAllocator> {
  struct Iterator {
    EffectPointer *cursor;
    Iterator() : cursor(0) {}
    Iterator(EffectPointer *p) : cursor(p) {}
    Iterator &operator=(EffectPointer *p) {
      cursor = p;
      return *this;
    }
    EffectPointer &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  EffectPointer *data() const {
    return static_cast<EffectPointer *>(BSTArrayHeapAllocator::data);
  }
  bool empty() const { return !size; }
  void end(Iterator &out) const { out = empty() ? 0 : data() + size; }
  void clearStorage() {
    EffectPointer *first = data();
    if (first) {
      unsigned count = size;
      if (count) {
        size_t left = count;
        do {
          first->~EffectPointer();
          ++first;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  Iterator begin() const { return empty() ? 0 : data(); }
  __forceinline void DetachAll() {
    auto &&it = begin();
    Iterator last;
    end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = *it;
      if (effect)
        effect->Detach();
    }
    clearStorage();
  }
};
class BGSLoadGameBuffer;
class ProcessLists {
public:
  void RevertTempEffects(BGSLoadGameBuffer *);
  char state[0xf8];
  TempEffectArray GlobalTempEffectA;
  BSSpinLock GlobalEffectsLock;
  TempEffectArray MagicEffectA;
  BSSpinLock MagicEffectsLock;
  TempEffectArray InterfaceEffectA;
  BSSpinLock InterfaceEffectsLock;
};
class BGSDecalManager {
public:
  void RemoveAllDecals(bool);
};
extern BGSDecalManager *BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

class BSTempEffectWeaponBlood {
public:
  static void ClearAllEffects();
};
// src: PC_PDB_2019 0x140f10470
void ProcessLists::RevertTempEffects(BGSLoadGameBuffer *) {
  {
    LockGuard lock(GlobalEffectsLock);
    GlobalTempEffectA.DetachAll();
    lock = LockGuard(&MagicEffectsLock);
    MagicEffectA.DetachAll();
    lock = LockGuard(&InterfaceEffectsLock);
    InterfaceEffectA.DetachAll();
  }
  BSTSingletonSDMBase_pinstanceS_BGSDecalManager->RemoveAllDecals(true);
  BSTempEffectWeaponBlood::ClearAllEffects();
}
}   // namespace ns_ProcessLists_RevertTempEffects

// @f4 0x140f10d10  game/ai/ProcessLists.cpp:6480
namespace ns_ProcessLists_AddActorToInitPackageLocationsQueue {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR;
class TESPackage;
class ActorPackageData;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;



class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();

    MiddleLowProcessData* pMiddleLow;                       // +0x00
    MiddleHighProcessData* pMiddleHigh;                     // +0x08
    HighProcessData* pHigh;                                 // +0x10
    ActorPackage CurrentPackage;                            // +0x18
    float fHourLastProcessed;                               // +0x48
    float fTimeAdjustmentsMade;                             // +0x4C
    unsigned int iDateLastProcessed;                        // +0x50
    CachedValues* pCachedValues;                            // +0x58
    int iNumberItemsActivate;                               // +0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;             // +0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;      // +0x78
    ObjectstoAcquire* pAcquireObject;                       // +0x88
    ObjectstoAcquire* pSavedAcquireObject;                  // +0x90
    float fEssentialDownTimer;                              // +0x98
    float fDeathTime;                                       // +0x9C
    float fTrackedDamage;                                   // +0xA0
    TESBoundObject* pItemBeingUsed;                         // +0xA8
    AITimer fCombatDelayTimer;                              // +0xB0
    BSPointerHandle<TESObjectREFR> hFollowTarget;           // +0xB8
    BSPointerHandle<TESObjectREFR> hTarget;                 // +0xBC
    BSPointerHandle<TESObjectREFR> hGenericLocation;        // +0xC0
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;  // +0xC4
    BGSListForm* pTargetFormList;                           // +0xC8
    unsigned int CurrentSpeakingTopicID;                    // +0xD0
    BSPointerHandle<TESObjectREFR> hPatrolLocation;         // +0xD4
    BSPointerHandle<TESObjectREFR> hIdleTarget;             // +0xD8
    short sFormListNumb;                                    // +0xDC
    unsigned char ucLowProcessFlags;                        // +0xDE
    unsigned char ucProcessLevel;                           // +0xDF
    bool bSkippedTimeStampForPathing;                       // +0xE0
    bool bIgnoringCombat;                                   // +0xE1
    bool bEndAlarmOnActor;                                  // +0xE2
    bool bEscortingPlayer;                                  // +0xE3
    bool bUpdateEditorDeadModel;                            // +0xE4
    bool bEditorDeadActive;                                 // +0xE5
    bool InitializingPosition;                              // +0xE6
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            if (static_cast<T*>(data)[i] == arItem)
                uiFound = i;
        }
        return uiFound;
    }

    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                       // +0x00
    BSTArray<BSTEventSink<Event>*> pSinksA;                 // +0x08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;      // +0x20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;    // +0x38
    signed char cNotifying;                                 // +0x50
};


class TESFile;
class TESFileContainer
{
public:
    TESFile** pFiles;   // name is a guess
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +0x08
    unsigned int iFormFlags;          // +0x10
    unsigned int iFormID;             // +0x14
    unsigned short sInGameFormFlags;  // +0x18
    unsigned char cFormType;          // +0x1A
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +0x00 guess
    NiPoint3A Location;                 // +0x10 guess
    TESBoundObject* pBaseObject;        // +0x20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +0xB8
    OBJ_REFR data;                               // +0xC0
    LOADED_REF_DATA* pLoadedData;                // +0xF0
    BGSInventoryList* pInventoryList;            // +0xF8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +0x100
    unsigned short usRefScale;                   // +0x108
    unsigned char eModelState;                   // +0x10A
    bool bPredestroyed;                          // +0x10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +0x2D0
    float fUpdateTargetTimer;                // +0x2D4
    NiPoint3 EditorLocCoord;                 // +0x2D8
    NiPoint3 EditorLocRot;                   // +0x2E4
    TESForm* pEditorLocForm;                 // +0x2F0
    BGSLocation* pEditorLocation;            // +0x2F8
    AIProcess* pCurrentProcess;              // +0x300
};

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class PositionPlayerEvent;
class Crime;
class BSTempEffect;
class MuzzleFlash;

class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor> ahActor);

    BSSemaphore MovementSyncSema;                                   // +0x10
    float fCrimeUpdateTimer;                                        // +0x18
    float fRemoveExcessDeadTimer;                                   // +0x1C
    int iNumberHighActors;                                          // +0x20
    int iNumberFullyEnabledHighActors;                              // +0x24
    int iCrimeNumber;                                               // +0x28
    BSPointerHandle<Actor> hStatdetect;                             // +0x2C
    bool bRunDetection;                                             // +0x30
    bool bShowDetectionStats;                                       // +0x31
    bool bProcessHigh;                                              // +0x32
    bool bProcessLow;                                               // +0x33
    bool bProcessMHigh;                                             // +0x34
    bool bProcessMLow;                                              // +0x35
    bool bProcessSche;                                              // +0x36
    bool bShowSubtitle;                                             // +0x37
    bool bUpdatingLowList;                                          // +0x38
    float fSecondsPassedNoProcess;                                  // +0x3C
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // +0x40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // +0x58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // +0x70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // +0x88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // +0xA0 one entry per process level
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                  // +0xC0 seven list pointers in the original layout
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;           // +0xF8
    BSSpinLock GlobalEffectsLock;                                   // +0x110
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;                // +0x118
    BSSpinLock MagicEffectsLock;                                    // +0x130
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;            // +0x138
    BSSpinLock InterfaceEffectsLock;                                // +0x150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;            // +0x158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;  // +0x168
    BSSimpleList<BSPointerHandle<Actor> > AliveActorList;           // +0x180
    BSSimpleList<BSPointerHandle<Actor> > IdleChatterActorList;     // +0x190
    BSSimpleList<BSPointerHandle<Actor> > RandomDialogueActorList;  // +0x1A0
    BSTArray<BSPointerHandle<Actor> > InitPackageLocationsQueue;    // +0x1B0
    BSSpinLock PackageLocationsQueueLock;                           // +0x1C8
};

// src: PC_PDB_2019 0x140f10d10
void ProcessLists::AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor> ahActor)
{
    BSSpinLock* pPackageLock = 0;
    AIProcess* pProcess = 0;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor)
    {
        pProcess = spactor->pCurrentProcess;
        if (pProcess)
        {
            ActorPackage* pPackage = pProcess->GetActorPackageThatIsRunning();
            pPackageLock = pPackage ? &pPackage->PackageLock : 0;
        }
    }

    BSAutoLock<BSSpinLock> kPackageLock(pPackageLock);
    BSAutoLock<BSSpinLock> kQueueLock(PackageLocationsQueueLock);

    if (pProcess)
        pProcess->InitializingPosition = true;

    if (InitPackageLocationsQueue.Find(ahActor) == 0xFFFFFFFF)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x70), false, 0, 0);
        InitPackageLocationsQueue.Add(ahActor);
    }
}
}   // namespace ns_ProcessLists_AddActorToInitPackageLocationsQueue

// @f4 0x140f10ef0  game/ai/ProcessLists.cpp:6527
namespace ns_ProcessLists_AddActorToInitAnimPositionQueue {

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }
private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

enum MEM_CONTEXT { kAnimationQueueMemory = 0x70 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class MemoryContextScope {
public:
    explicit MemoryContextScope(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Find(const T& value) const
    {
        unsigned int found = -1;
        for (unsigned int i = 0; i < this->size && found == UINT32_MAX; ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                found = i;
        }
        return found;
    }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
    }
};

class ProcessLists {
public:
    void AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> actor);
private:
    char beforeQueue[0x1c8];
    BSSpinLock initAnimPositionLock;
    BSTArray<BSPointerHandle<Actor> > initAnimPositionQueue;
};

// src: PC_PDB_2019 0x140f10ef0
void ProcessLists::AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> ahActor)
{
    BSAutoLock<BSSpinLock> lock(initAnimPositionLock);
    if (initAnimPositionQueue.Find(ahActor) == UINT32_MAX) {
        MemoryContextScope context(kAnimationQueueMemory);
        initAnimPositionQueue.PushBack(ahActor);
    }
}
}   // namespace ns_ProcessLists_AddActorToInitAnimPositionQueue

// @f4 0x140f11100  game/ai/ProcessLists.cpp:6542
namespace ns_ProcessLists_AddToSyncQueue {
struct ReferenceHandle
{
    uint64_t value;
};

struct ReferenceArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    uint32_t Find(const ReferenceHandle& handle) const
    {
        const uint32_t count = base.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const ReferenceHandle*>(heap.data)[index].value == handle.value)
                found = index;
        }
        return found;
    }
};

struct ProcessLists
{
    uint8_t unk00[0x1c8];
    BSSpinLock lock;
    uint8_t unk1d0[0x18];
    ReferenceArray SyncPositionQueue;
    void AddToSyncQueue(const ReferenceHandle& handle);
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void BSTArray_Add_SyncQueueObj(ReferenceArray* array, const ReferenceHandle& handle);

void ProcessLists::AddToSyncQueue(const ReferenceHandle& arspQueueObj)
{
    BSAutoLock<BSSpinLock> guard(lock);

    AllocationContext scope;
    scope.Enter(0x70);

    uint32_t index = SyncPositionQueue.Find(arspQueueObj);
    if (index == UINT32_MAX)
        BSTArray_Add_SyncQueueObj(&SyncPositionQueue, arspQueueObj);

    scope.Leave();
}
}   // namespace ns_ProcessLists_AddToSyncQueue

// @f4 0x140f111f0  game/ai/ProcessLists.cpp:6614
namespace ns_ProcessLists_FindBipedAnimHitEffect {
class BGSArtObject;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};

enum TEMP_EFFECT_TYPE { kUnspecifiedEffect = 0 };
enum EffectVisitResult { kStop, kContinue };

struct FindBipedAnimHitEffectFunctor {
    void SetTarget(ObjectRefHandle target, BGSArtObject* artObject)
    {
        effectType = kUnspecifiedEffect;
        subject = target;
        art = artObject;
        effect = 0;
    }

    TEMP_EFFECT_TYPE effectType;
    ObjectRefHandle subject;
    BGSArtObject* art;
    BSTempEffect* effect;
};

EffectVisitResult BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(BSTArray<NiPointer<BSTempEffect> >& effects, FindBipedAnimHitEffectFunctor& finder);

class ProcessLists {
public:
    BSTempEffect* FindBipedAnimHitEffect(ObjectRefHandle subject, BGSArtObject* art);

private:
    unsigned char beforeMagicEffects[0x118];
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

// src: PC_PDB_2019 0x140f111f0
BSTempEffect* ProcessLists::FindBipedAnimHitEffect(ObjectRefHandle ahActor, BGSArtObject* apArtObj)
{
    FindBipedAnimHitEffectFunctor functor;
    {
        BSAutoLock<BSSpinLock> guard(MagicEffectsLock);
        functor.SetTarget(ahActor, apArtObj);
        BSAutoLock<BSSpinLock> visitGuard(MagicEffectsLock);
        BSTArray_ForEach_NiPointer_BSTempEffect_FindTempEffectFunctor_ProcessLists_2(MagicEffectA, functor);
    }
    return functor.effect;
}
}   // namespace ns_ProcessLists_FindBipedAnimHitEffect

// @f4 0x140f11ff0  game/ai/ProcessLists.cpp:218
namespace ns_CheckFaceVisible {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BSFaceGenNiNode;


// src: PC_PDB_2019 IMovementState
class IMovementState {
public:
    virtual ~IMovementState();
};


struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;

// src: PC_PDB_2019 PerkValueEvents
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}

// src: PC_PDB_2019 IPostAnimationChannelUpdateFunctor
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// A small array (BSTSmallArray<SpellItem*,1>, the value arrays of ActorValueStorage).  src: PC_PDB_2019 (BSTSmallArray layout, 0x18 bytes)
struct Unknown_SmallArray {
    uint32_t uiAllocSize;
    void* pData;
    uint32_t uiSize;
};

// The actor value storage of an actor.  src: PC_PDB_2019 ActorValueStorage (0x38 bytes)
struct ActorValueStorage {
    Unknown_SmallArray BaseValuesA;
    Unknown_SmallArray ModifiersA;
    uint64_t AVLock;
};

// Damage, permanent and temporary modifiers of an actor value.  src: PC_PDB_2019 Modifiers
struct Modifiers {
    float fDamage;
    float fPermanent;
    float fTemporary;
};

class BGSLocation;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class MagicItem;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent> {
public:
    // src: f4decomp_symbols.json (Actor::GetFaceNodeSkinned, vtable slot 0x408)
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    int eCriticalStage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    float fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    Unknown_SmallArray AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BSTSmartPointer<BipedAnim> spBiped;
    unsigned int AddingToOrRemovingFromScene;
    unsigned int uiPerkArrayLockWriter;
    unsigned int uiPerkArrayLockCount;
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    float fLastUpdate;
    unsigned int iLastSeenTime;
    float fArmorRating;
    float fArmorBaseFactorSum;
    unsigned int nVisFlags : 4;
    bool bRaceSwitchPending : 1;
    char cSoundCallBackSet;
    bool bTrespassing;
};




class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

// src: PC_PDB_2019 NiObject
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
};

// src: PC_PDB_2019 BSFaceGenNiNode
class BSFaceGenNiNode : public NiNode {
};

// Whether the actor's face is drawn: all three visibility flags set and the face node not culled.
// src: PC_PDB_2019 0x140f11ff0 (CheckFaceVisible, anonymous namespace)
bool CheckFaceVisible(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle)
{
    bool bVisible = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, spactor);
    if (spactor && (spactor->nVisFlags & 7) == 7) {
        BSFaceGenNiNode* pFaceNode = spactor->GetFaceNodeSkinned();
        bVisible = pFaceNode ? !pFaceNode->GetAppCulled() : false;
    }
    return bVisible;
}
}   // namespace ns_CheckFaceVisible

// @f4 0x140f12c20  game/ai/ProcessLists.cpp:1734
#pragma push_macro("VSLOT")
namespace ns_UpdatePoseBounds {
#define VSLOT(n) virtual void VirtualSlot##n();




class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };
};

class hknpScaledConvexShape : public hknpShape
{
};

struct hknpActivationBehavior
{
    enum Enum
    {
        ACTIVATE = 0,
        DO_NOT_ACTIVATE = 1
    };
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x48];
    const hknpShape* m_shape;          // 48
    hkUint8 m_pad50[0x60 - 0x50];
    hknpBodyId m_id;                   // 60
    hkUint8 m_pad64[0x90 - 0x64];
};

// src: map names (hknpBSWorld::DeferPhysicsCommands 0x141d6c760, setScaledConvexShapeScale 0x141d6d650, setBodyPosition
// 0x141d6cf60); the four access-mark members have no map names (bodies seen in bhkAutoWorldMark 0x140064d40 / 0x1400586c0)
class hknpBSWorld
{
public:
    static void DeferPhysicsCommands(bool abDefer);
    void setScaledConvexShapeScale(hknpBodyId bodyId, hknpScaledConvexShape* shape, const hkVector4f& scale, hknpShape::ScaleMode mode);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);

    void hknpBSWorld_markForWrite();   // markForWrite
    void markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: map (bhkAutoWorldMark: constructor 0x140064d40, destructor 0x1400586c0; world pointer at +0, MarkType at +8,
// kNone = 2). The map's constructor takes const bhkWorld* and reads its hknpBSWorld; here the mark is built from the
// hknpBSWorld that bhkNPCollisionObject::AccessWorld returns (no load through a bhkWorld in the game's code), and the
// temporary is moved into the loop-scope mark (move-assign form as in the site-verified 0x141d90840)
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkAutoWorldMark() : pWorld(0), eMark(kNone) {}

    bhkAutoWorldMark(hknpBSWorld* apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Mark();
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()   // kept copy 0x1400586c0
    {
        if (pWorld)
        {
            Unmark();
            pWorld = 0;
            eMark = kNone;
        }
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    // src: reasoned name (the kept constructor and destructor select the read or write member by eMark inline)
    void Mark()
    {
        if (eMark == kRead)
            pWorld->markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->unmarkForRead();
        else
            pWorld->unmarkForWrite();
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
    hknpBSWorld* AccessWorld();   // AccessWorld
};

class BSAnimationGraphManager;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace RagdollSystemUtils
{
    struct GetRagdollPoseAABBFunctor
    {
        GetRagdollPoseAABBFunctor(hkAabb& arAabb) : pAabb(&arAabb), bFound(false) {}

        hkAabb* pAabb;   // 00
        bool bFound;     // 08
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    long uiRefCount;   // 08
};

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // +0x20

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arManager) const { return GetAnimationGraphManagerImpl(arManager); }   // kept copy 0x1400d9800

    // src: reasoned name (the PDB lists no manager pointer among UpdatePoseBounds' locals, so it lives in an inlined
    // helper that visits every graph of the holder's manager)
    template <class F>
    void ForEachAnimationGraph(F& arFunctor) const
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManager(spManager))
            spManager->ForEachAnimationGraph(arFunctor);
    }
};



struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138)
    // overloaded virtuals land in reverse declaration order: Get3D(bool) +0x458, Get3D() +0x460
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
};

class Actor : public TESObjectREFR
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator {
    public:
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
        const T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
    const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
    // the capture of UpdatePoseBounds' scene-graph visit (the map names the functor by this lambda hash)
    struct lambda_bd804c1ca710f6a96648a58e539dfe2a
    {
        lambda_bd804c1ca710f6a96648a58e539dfe2a(hkAabb& arAabb) : pAabb(&arAabb) {}
        hkAabb* pAabb;
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kStop = 0,
        kContinue = 1
    };

    // BSVisit::TraverseScenegraphNPCollision<lambda_bd804c1ca710f6a96648a58e539dfe2a>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apObject, const lambda_bd804c1ca710f6a96648a58e539dfe2a& arFunctor);
}

namespace
{
// src: PC_PDB_2019 0x140f12c20
void UpdatePoseBounds(const BSScrapArray<BSTTuple<Actor*, bhkNPCollisionObject*> >& arActorAndPoseBoundA)
{
    if (arActorAndPoseBoundA.IsEmpty())
        return;

    hknpBSWorld::DeferPhysicsCommands(true);
    bhkAutoWorldMark kMark;
    for (const BSTTuple<Actor*, bhkNPCollisionObject*>& kEntry : arActorAndPoseBoundA)
    {
        if (!kEntry.second->GetBodyId().isValid())
            continue;

        hkAabb ragdollPoseAABB;
        ragdollPoseAABB.setEmpty();
        RagdollSystemUtils::GetRagdollPoseAABBFunctor funct(ragdollPoseAABB);
        kEntry.first->ForEachAnimationGraph(funct);
        if (!funct.bFound || !ragdollPoseAABB.isValid())
            BSVisit::TraverseScenegraphNPCollision(kEntry.first->Get3D(false), lambda_bd804c1ca710f6a96648a58e539dfe2a(ragdollPoseAABB));

        hknpBSWorld* pWorld = kEntry.second->AccessWorld();
        if (ragdollPoseAABB.isValid() && pWorld)
        {
            kMark = bhkAutoWorldMark(pWorld, bhkAutoWorldMark::kRead);
            const hknpBody* pBody = kEntry.second->GetBody();
            // Q14: the scaled shape is read before the box math (the game loads it there), and the centre before the half extents
            hknpScaledConvexShape* pShape = const_cast<hknpScaledConvexShape*>(static_cast<const hknpScaledConvexShape*>(pBody->m_shape));
            hkVector4f poseBoundCenter;
            ragdollPoseAABB.getCenter(poseBoundCenter);
            hkVector4f poseBoundScale;
            ragdollPoseAABB.getHalfExtents(poseBoundScale);
            pWorld->setScaledConvexShapeScale(pBody->m_id, pShape, poseBoundScale, hknpShape::SCALE_VERTICES);
            pWorld->setBodyPosition(pBody->m_id, poseBoundCenter, hknpActivationBehavior::ACTIVATE);
        }
    }
    hknpBSWorld::DeferPhysicsCommands(false);
}
}
}   // namespace ns_UpdatePoseBounds
#pragma pop_macro("VSLOT")

// @f4 0x140f13180  game/ai/ProcessLists.cpp:2845
#pragma push_macro("VF1")
#pragma push_macro("VF8")
namespace ns_ProcessLists_lambda_af77669a_operator_call {
#define VF1(n) virtual void vf##n();
#define VF8(a) VF1(a##0) VF1(a##1) VF1(a##2) VF1(a##3) VF1(a##4) VF1(a##5) VF1(a##6) VF1(a##7)

enum PROCESS_TYPE { PT_NONE = -1 };

class TESObjectCELL;
class TESFile;
class ExtraDataList;
class BGSEncounterZone;
class Actor;
class TESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() { this->iBits = 0; }
    BSPointerHandle(const BSPointerHandle &other) { this->iBits = other.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESForm {
public:
    virtual ~TESForm();
    void SetNeedToChangeProcess(bool abChange);
    TESFile *GetFile(int aiIndex) const;
    char pad08[8];
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
    char pad1b[5];
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool IsIgnored() const { return (iFormFlags >> 21) & 1; }
};

class BGSEncounterZone {
public:
    char pad[0x32];
    unsigned char cFlags;
};

class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR *apRef);
    char pad[0x44];
    unsigned char cellState;
};

class ExtraDataList {
public:
    BSSimpleList<ObjectHandle> *GetDroppedItemList();
    void SetItemDropper(ObjectHandle ahDropper);
    void RemoveDroppedItemList();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VF8(a0) VF8(a1) VF8(a2) VF8(a3) VF8(a4) VF8(a5) VF8(a6) VF8(a7)
    VF8(b0) VF8(b1) VF8(b2) VF8(b3) VF8(b4) VF8(b5) VF8(b6) VF8(b7)
    VF8(c0) VF8(c1) VF8(c2) VF8(c3) VF8(c4) VF8(c5) VF8(c6)
    VF1(d0) VF1(d1) VF1(d2) VF1(d3) VF1(d4) VF1(d5) VF1(d6)
    virtual bool IsDead(bool abNotEssential) const;
    VF1(e0) VF1(e1) VF1(e2) VF1(e3) VF1(e4) VF1(e5) VF1(e6) VF1(e7) VF1(e8) VF1(e9) VF1(e10)
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    bool GetRefRespawns() const;
    BGSEncounterZone *GetEncounterZone() const;
    bool GetEditorDead() const;
    bool GetQuestObject() const;
    void MarkAsDeleted();
    ObjectHandle GetHandle();
    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    char padc0[0x100 - 0xc0];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
};

class AIProcess {
public:
    struct Package {
        char pad[0x24];
        unsigned char ucType;
    };
    bool IsAFollower() const;
    void SetFollower(bool abFlag);
    char pad00[0x20];
    Package *pPackage;
};

template <class T, class Owner>
class NiTFlags {
public:
    T uiFlags;
    void SetBit(T aBit, bool abSet) {
        if (abSet)
            uiFlags |= aBit;
        else
            uiFlags &= ~aBit;
    }
};

class Actor : public TESObjectREFR {
public:
    bool GetEssential(bool abIncludeProtected) const;
    bool ShouldReset(unsigned auiCurrentTime, bool abAllowHigh) const;
    PROCESS_TYPE GetCurrentProcessType() const;
    ActorHandle GetActorHandle();
    void DeleteCurrentProcess();
    bool ChangeProcessLevel(bool &abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    bool MovetoLow(bool abTempChangeListadd);
    char pad110[0x2d0 - 0x110];
    NiTFlags<unsigned int, Actor> m_uFlags;
    char pad2d4[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
};

template <class T>
class NiPointer {
public:
    T *pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class ProcessLists {
public:
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};


template <class T, class Alloc, unsigned N>
class BSTObjectArena {
public:
    unsigned Add(T &&amValue);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};


// BSSimpleList<ObjectHandle>::IsEmpty and RemoveHead (the shared header has no members)
extern bool BSSimpleList_IsEmpty(const BSSimpleList<ObjectHandle> *self);
extern void BSSimpleList_RemoveHead(BSSimpleList<ObjectHandle> *self, void *apDeallocateFn, void *apArg);
// TESObjectREFR::GetPersistFlagValue and Actor::GetProcessLevel
extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR *self);
extern int Actor_GetProcessLevel(const Actor *self);
extern TES *tes_2;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;

// captures of the lambda, in order
struct CleanupClosure {
    ProcessLists *pProcessLists;
    BSTObjectArena<ObjectHandle, BSTObjectArenaScrapAlloc, 32> *pDeleteList;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// src: PC_PDB_2019 0x140f13180
BSContainer::ForEachResult ProcessLists_lambda_af77669a_operator_call(const CleanupClosure *self, const ObjectHandle &ahItem, bool &abRemove) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahItem, spitem);
    Actor *pActor = 0;
    if (spitem)
        pActor = spitem->ucFormType == 0x41 ? static_cast<Actor *>(spitem.pObject) : 0;
    if (!pActor) {
        abRemove = true;
    } else if (!pActor->IsIgnored() && pActor->eModelState != 4 &&
               !(pActor->pParentCell && pActor->pParentCell->cellState == 2)) {
        if (pActor->IsDead(false) && !pActor->GetEssential(true) && pActor->GetRefRespawns() &&
            !tes_2->IsCellLoaded(pActor->pParentCell, false) &&
            pActor->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false)) {
            BGSEncounterZone *pZone = pActor->GetEncounterZone();
            if (!(pZone && (pZone->cFlags & 1))) {
                if (!pActor->GetEditorDead())
                    pActor->Resurrect(true, false);
                BSSimpleList<ObjectHandle> *pList = pActor->spExtraList->GetDroppedItemList();
                while (pList) {
                    if (BSSimpleList_IsEmpty(pList)) {
                        pActor->spExtraList->RemoveDroppedItemList();
                        break;
                    }
                    NiPointer<TESObjectREFR> spdropref;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pList->m_item, spdropref);
                    if (spdropref) {
                        spdropref->spExtraList->SetItemDropper(ObjectHandle());
                        if (!spdropref->GetQuestObject())
                            spdropref->MarkAsDeleted();
                    }
                    BSSimpleList_RemoveHead(pList, 0, 0);
                }
                abRemove = true;
                pActor->m_uFlags.SetBit(0x200, false);
            }
        } else if (pActor->IsDisabled()) {
            if (pActor->pCurrentProcess)
                self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
            pActor->DeleteCurrentProcess();
            abRemove = true;
            pActor->m_uFlags.SetBit(0x200, false);
        } else if (pActor->iFormFlags & 0x20000) {
            pActor->SetNeedToChangeProcess(false);
            abRemove = true;
            pActor->m_uFlags.SetBit(0x200, false);
            if (pActor->IsDeleted() && !pActor->GetFile(-1) && !TESObjectREFR_GetRefPersists(pActor)) {
                if (pActor->pCurrentProcess)
                    self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
                self->pDeleteList->Add(pActor->GetHandle());
            } else if (pActor->IsDeleted() || pActor->IsDisabled()) {
                if (pActor->pCurrentProcess) {
                    pActor->MovetoLow(false);
                    self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
                    pActor->DeleteCurrentProcess();
                }
            } else if (pActor->pCurrentProcess && pActor->pCurrentProcess->IsAFollower()) {
                if (!(pActor->pCurrentProcess->pPackage &&
                      static_cast<unsigned char>(pActor->pCurrentProcess->pPackage->ucType - 1) <= 1)) {
                    pActor->pCurrentProcess->SetFollower(false);
                    self->pProcessLists->AddReference(pActor->GetActorHandle(),
                                                      static_cast<PROCESS_TYPE>(Actor_GetProcessLevel(pActor)));
                }
            } else {
                bool bDeleteMeOut;
                pActor->ChangeProcessLevel(bDeleteMeOut, false, true);
                if (bDeleteMeOut) {
                    if (pActor->pParentCell)
                        pActor->pParentCell->RemoveReference(pActor);
                    self->pDeleteList->Add(pActor->GetHandle());
                } else if (pActor->iFormFlags & 0x20000) {
                    pActor->SetNeedToChangeProcess(false);
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ProcessLists_lambda_af77669a_operator_call
#pragma pop_macro("VF1")
#pragma pop_macro("VF8")

// @f4 0x140f14380  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_ProcessLists_lambda_f4f4805a_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int ProcessLists_lambda_8375d86d_operator_call(void* apOwner, TESObjectREFR* apRef);

int ProcessLists_lambda_f4f4805a_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return ProcessLists_lambda_8375d86d_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_f4f4805a_operator_call

// @f4 0x140f14410  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_ProcessLists_lambda_d8eb4181_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int ProcessLists_lambda_918b3694_operator_call(void* apOwner, TESObjectREFR* apRef);

int ProcessLists_lambda_d8eb4181_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return ProcessLists_lambda_918b3694_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_lambda_d8eb4181_operator_call

// @f4 0x140f148f0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTempEffect {
// src: PC_PDB_2019 0x140f148f0
#define BSTARRAY_SPECIAL_MEMBERS



typedef NiPointer<BSTempEffect> TempEffectPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TempEffectPointer, BSTArrayHeapAllocator>::AppendTo<TempEffectPointer, BSTArrayHeapAllocator>(
    BSTArray<TempEffectPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTempEffect
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f14d50  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_SyncQueueObj {

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    enum SYNC_STATUS { SYNC_OK, SYNC_WAIT, SYNC_FAIL };
    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;

    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }

protected:
    const T* pCurrent;
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    typedef BSTArrayConstIterator<T> Base;
public:
    explicit BSTArrayIterator(T* current) : Base(current) {}
    BSTArrayIterator(const BSTArrayIterator& other) : Base(other) {}

    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() {
        ++this->pCurrent;
        return *this;
    }
};

typedef BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> SyncPointer;

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

class ProcessSyncPositionQueuePredicate {
public:
    BSContainer::ForEachResult operator()(SyncPointer& arObj, bool& abRemove) const {
        abRemove = !arObj.pPtr || arObj.pPtr->QueuedSync() != SyncQueueObj::SYNC_WAIT;
        return BSContainer::Continue;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* items() { return static_cast<T*>(this->data); }
    Iterator begin() {
        return Iterator(size == 0 ? 0 : items());
    }
    Iterator end() {
        return Iterator(size == 0 ? 0 : items() + size);
    }
    void Remove(unsigned index, unsigned count);

    Iterator RemoveAt(Iterator where) {
        unsigned index = static_cast<unsigned>(&*where - items());
        Remove(index, 1);
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }

    Iterator RemoveFast(Iterator where) {
        unsigned index = static_cast<unsigned>(&*where - items());
        unsigned remaining = size - index - 1;
        unsigned moveCount = remaining < 1 ? remaining : 1;
        items()[index].~T();
        MoveItems(items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }

public:
    template<class Predicate>
    void ConditionalRemove(const Predicate& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140f14d50
template<> template<>
void BSTArray<SyncPointer, BSTArrayHeapAllocator>::ConditionalRemove<ProcessSyncPositionQueuePredicate>(
    const ProcessSyncPositionQueuePredicate& aFunctor, bool abRemoveFast) {
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_SyncQueueObj

// @f4 0x140f15030  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_298eee52 {
class NiLight;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class PerformOpFunc;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};


template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" void DeferredDeleter_Add_BSTempEffect(const NiPointer<BSTempEffect>& effect);

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

class ParticlePredicate {
public:
    NiAVObject* const& followObject;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry, bool& remove) const {
        BSTempEffectParticle* particle = entry.m_pObject->GetType() == TEMP_EFFECT_PARTICLE
            ? static_cast<BSTempEffectParticle*>(entry.m_pObject) : 0;
        if (particle && particle->spFollowObject.m_pObject == followObject) {
            if (particle->spParticleObject.m_pObject)
                particle->spParticleObject.m_pObject->SetAppCulled(true);
            particle->pCell = 0;
            DeferredDeleter_Add_BSTempEffect(particle);
            remove = true;
        }
        return BSContainer::Continue;
    }

};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void ConditionalRemove(const Predicate&, bool);
};

// src: PC_PDB_2019 0x140f15030
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove(
    const ParticlePredicate& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_298eee52

// @f4 0x140f158e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_d8d3e44b {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};




// Queues an effect for the temp-effect cleanup (it tests the pointer itself).
void DeferredDeleter_Add_BSTempEffect(const NiPointer<BSTempEffect>& arspEffect);

// Picks the effects of one cell: it unhooks them from the cell and says whether they go with it.
// src: PC_PDB_2019 (RemoveMatchingCellFunctor, in an anonymous namespace of the source file; member name inferred)
struct RemoveMatchingCellFunctor
{
    bool operator()(BSTempEffect* apEffect) const
    {
        if (apEffect->pCell != pCell)
            return false;
        apEffect->pCell = 0;
        return apEffect->GetClearWhenCellIsUnloaded();
    }

    TESObjectCELL* pCell;
};

// The functor ClearEffectsIf<RemoveMatchingCellFunctor> (0x140f14c90) passes: it drops the effects the cell functor picks
// (and empty slots), queueing the dropped effects for cleanup.
// src: PC_PDB_2019 (<lambda_d8d3e44b2bc95c132638f1d5ee33569c>; capture name inferred)
struct lambda_d8d3e44b2bc95c132638f1d5ee33569c
{
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arspEffect, bool& abShouldDelete) const
    {
        abShouldDelete = !arspEffect || rFunctor(arspEffect);
        if (abShouldDelete && arspEffect)
            DeferredDeleter_Add_BSTempEffect(arspEffect);
        return BSContainer::kContinue;
    }

    RemoveMatchingCellFunctor& rFunctor;
};

// src: PC_PDB_2019 0x140f158e0
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d8d3e44b2bc95c132638f1d5ee33569c>(
    const lambda_d8d3e44b2bc95c132638f1d5ee33569c& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_d8d3e44b

// @f4 0x140f16450  bscore/BSTArray.h:700
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ForEach_lambda_4ce17ca0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the local)
// src: PDB 1.10.155 (classes, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, the handle comparison with its parameter, the member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};


// src: PDB 1.10.155 (struct, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class, the base, the enumeration and its enumerators, the virtual functions)
class SyncQueueObj : public BSIntrusiveRefCounted
{
public:
    enum SYNC_STATUS
    {
        SYNC_OK = 0,
        SYNC_WAIT = 1,
        SYNC_FAIL = 2
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0x20)
class RefrInteraction : public SyncQueueObj
{
public:
    virtual ~RefrInteraction();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActorHandle() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;         // 10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;  // 14
    bool bSynced;                                                           // 18
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the copy constructor with its parameter, the destructor, the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};




// src: PDB 1.10.155 (class template, the base, the members, the nested Page, Reserve; the size, 0x40)
template <class T, class TAllocator, unsigned int BufferCount>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[BufferCount * sizeof(T)];
        Page* pNext;
    };

    static const unsigned __int64 BufferSizeC;

    unsigned int Add(const T& arElem)
    {
        T* pElem = static_cast<T*>(Reserve());
        new (pElem) T(arElem);
        return Size - 1;
    }

private:
    void* Reserve();

public:

    Page* pHead;        // 08
    Page** ppTail;      // 10
    Page* pCurr;        // 18
    Page* pAvail;       // 20
    char* pCurrAddPos;  // 28
    char* pCurrHeadPos; // 30
    unsigned int Size;  // 38
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};


// a .data global with no name in the shared map: the player handle (hPlayer, src: PDB 1.10.155)
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the closure's member)
class lambda_4ce17ca0045126f182223c5ee4a39615
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> aspPassenger) const
    {
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = aspPassenger->QActorHandle();
        if (hActor != hPlayer_2) dependentA.Add(hActor);
        return BSContainer::Continue;
    }

    BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTObjectArenaScrapAlloc, 32>& dependentA;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    // BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_4ce17ca0045126f182223c5ee4a39615> >
    // (functor) (src: PDB 1.10.155): the one instance this unit defines; it is written under its FUN_ name.
    BSContainer::ForEachResult ForEach(const lambda_4ce17ca0045126f182223c5ee4a39615& functor);
};

BSContainer::ForEachResult
    BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(
        const lambda_4ce17ca0045126f182223c5ee4a39615& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (auto& aspInteraction : *this)
    {
        eResult = functor(aspInteraction);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_4ce17ca0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f16820  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d8eb4181 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};




class TESFile;



// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class lambda_918b3694d51d9d2e85cc022d2bb6f81d;
BSContainer::ForEachResult ProcessLists_lambda_918b3694_operator_call(const lambda_918b3694d51d9d2e85cc022d2bb6f81d&, TESObjectREFR*);

struct lambda_d8eb41814ac09ecf1d970651c001d6bd
{
    const lambda_918b3694d51d9d2e85cc022d2bb6f81d& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? ProcessLists_lambda_918b3694_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    // Iterator and member names are guesses.
    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140f16820
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const lambda_d8eb41814ac09ecf1d970651c001d6bd&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d8eb4181

// @f4 0x140f16910  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f4f4805a {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; ProcessLists_lambda_8375d86d_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult ProcessLists_lambda_8375d86d_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_f4f4805a6802a7e5709227ea97dc6c2a>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? ProcessLists_lambda_8375d86d_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140f16910
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f4f4805a

// @f4 0x140f16af0  game/ai/ProcessLists.h:486
namespace ns_ProcessLists_ForEachMagicTempEffect_PopMatchingEffectsFunctor {
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void BSTArray_ForEach_PopMatchingEffectsFunctor(void* member, void* arg);

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_PopMatchingEffectsFunctor(char* self, void* aVisitor)
{
    LockScope guard((BSSpinLock*)(self + 0x130));
    BSTArray_ForEach_PopMatchingEffectsFunctor(self + 0x118, aVisitor);
}
}   // namespace ns_ProcessLists_ForEachMagicTempEffect_PopMatchingEffectsFunctor

// @f4 0x140f16b70  game/ai/ProcessLists.h:486
namespace ns_ProcessLists_ForEachMagicTempEffect_PushMatchingEffectsFunctor {
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void BSTArray_ForEach_PushMatchingEffectsFunctor(void* member, void* arg);

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_PushMatchingEffectsFunctor(char* self, void* aVisitor)
{
    LockScope guard((BSSpinLock*)(self + 0x130));
    BSTArray_ForEach_PushMatchingEffectsFunctor(self + 0x118, aVisitor);
}
}   // namespace ns_ProcessLists_ForEachMagicTempEffect_PushMatchingEffectsFunctor

// @f4 0x140f16bf0  game/ai/ProcessLists.h:486
namespace ns_ProcessLists_ForEachMagicTempEffect_SuspendReferenceTempEffectFunctor {
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void BSTArray_ForEach_SuspendReferenceTempEffectFunctor(void* member, void* arg);

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_SuspendReferenceTempEffectFunctor(char* self, void* aVisitor)
{
    LockScope guard((BSSpinLock*)(self + 0x130));
    BSTArray_ForEach_SuspendReferenceTempEffectFunctor(self + 0x118, aVisitor);
}
}   // namespace ns_ProcessLists_ForEachMagicTempEffect_SuspendReferenceTempEffectFunctor

// @f4 0x140f172f0  game/ai/ProcessLists.cpp:6143
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctorFilter {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
struct BSScrapArrayAllocator {
  ScrapHeap* scrapHeap;
  ActorPtr* data;
  unsigned capacity;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, void*, unsigned, unsigned) throw();
struct ScrapFunctor {
  const void* const* vtable;
  BSScrapArrayAllocator* allocator;
};
template<class Allocator>
struct CollectedActors : Allocator {
  BSTArrayBase arrayBase;
  ActorPtr* appendSlot() {
    ScrapFunctor functor = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this };
    unsigned index = BSTArrayBase_AddUninitialized(&arrayBase, &functor, this->capacity, sizeof(ActorPtr));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index == unsigned(-1) ? 0 : &this->data[index];
  }
};
struct GetActorsFilter {
  virtual ~GetActorsFilter();
  virtual bool accepts(Actor*) const throw();
};
namespace {
template<class Allocator>
struct GetActorsbyPtrFunctorFilter {
  CollectedActors<Allocator>& output;
  const GetActorsFilter& predicate;
};
}
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
  template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, Visitor& aVisitor) const;
};
template<>
// src: PC_PDB_2019 0x140f172f0
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius,
                      GetActorsbyPtrFunctorFilter<BSScrapArrayAllocator>& aVisitor) const {
  for (ActorHandle hactor : highActors) {
    Actor* spotherActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spotherActor);
    Actor* current = spotherActor;
    if (current) {
      const NiPoint3A delta = current->position - NiPoint3A(arCenter);
      const float xSquared = delta.x * delta.x;
      float distance = xSquared + delta.y * delta.y + delta.z * delta.z;
      if (!(distance >= afRadius * afRadius) && aVisitor.predicate.accepts(current)) {
        ActorPtr* slot = aVisitor.output.appendSlot();
        if (slot) {
          new (slot) ActorPtr(current);
          current = spotherActor;
          slot->ptr = current;
        }
      }
      current->release();
    }
  }
  Actor* player = pPlayer_2;
  float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
  if (!(distance >= afRadius * afRadius)) {
    ActorPtr selected(player);
    if (aVisitor.predicate.accepts(selected.ptr)) {
      ActorPtr* slot = aVisitor.output.appendSlot();
      if (slot) {
        new (slot) ActorPtr(selected.ptr);
        slot->ptr = selected.ptr;
      }
    }
  }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetActorsbyPtrFunctorFilter

// @f4 0x140f175b0  game/ai/ProcessLists.cpp:6143
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetClosestActorPtrFunctor {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    NiPoint3A operator-(const NiPoint3A &other) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
    }
    float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long references;
    void release() throw() {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
    char referenceState[0x90];
    NiPoint3A angle, position;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(T *object) : ptr(object) { if (ptr) _InterlockedIncrement(&ptr->references); }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->references);
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->references) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }

};
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    const ActorHandle *begin() const { return empty() ? 0 : static_cast<ActorHandle *>(data); }
    const ActorHandle *end() const { return empty() ? 0 : static_cast<ActorHandle *>(data) + size; }
};
class ProcessLists {
    template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3 &arCenter, float afRadius, Visitor &aVisitor) const;
    char processTimersAndFlags[0x40];
    ActorHandles HighActorHandleArray;
};
namespace { struct GetClosestActorPtrFunctor {
    NiPointer<Actor> &result;
    float bestDistance;
    void consider(Actor *const &actor, float distance) throw() {
        if (!(distance >= bestDistance)) {
            bestDistance = distance;
            result.Set(actor);
        }
    }
};

}

// src: PC_PDB_2019 0x140f175b0
template<> void ProcessLists::GetActorsWithinRangeOfPoint<GetClosestActorPtrFunctor>(const NiPoint3 &arCenter, float afRadius, GetClosestActorPtrFunctor &aVisitor) const {
    for (ActorHandle hactor : HighActorHandleArray) {
        NiPointer<Actor> spotherActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spotherActor);
        Actor *actor = spotherActor.ptr;
        if (actor) {
            float distance = (actor->position - NiPoint3A(arCenter)).lengthSquared();
            if (!(distance >= afRadius * afRadius))
                aVisitor.consider(actor, distance);
        }
    }
    Actor *player = pPlayer_2;
    float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
    if (!(distance >= afRadius * afRadius)) {
        NiPointer<Actor> selected(player);
        aVisitor.consider(selected.ptr, distance);
    }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_GetClosestActorPtrFunctor

// @f4 0x140f18090  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Actor {
template<unsigned FreeListBits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned handle;
public:
    BSUntypedPointerHandle() : handle(0) {}
    ~BSUntypedPointerHandle() { handle = 0; }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_Actor(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    Queue Queued, Free;
    ObjQueueBase();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef PtrMultiProdCons<ActorHandle, 2048, 0> HandleQueue;

// src: PC_PDB_2019 0x140f18090
template <> ObjQueueBase<HandleQueue, ActorHandle, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_Actor(&Free, &ObjectA[i]);
}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Actor

// @f4 0x140f196a0  game/ai/ProcessLists.cpp:306
namespace ns_UpdateAndRemoveFunctor_operator_call {


namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>: data, capacity, size)
class TempEffectArray
{
public:
    class iterator
    {
    public:
        iterator(BSTempEffect* const* apCurrent) : pCurrent(apCurrent) {}
        BSTempEffect* operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        BSTempEffect* const* pCurrent;
    };

    iterator begin() const
    {
        BSTempEffect* const* pBegin = 0;
        if (uiSize)
            pBegin = pData;
        return iterator(pBegin);
    }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    // Calls the functor on every element until it asks to stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (arFunctor(*kIter) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    BSTempEffect** pData;      // 0x00
    unsigned int uiCapacity;   // 0x08
    char cArray0C[0x04];
    unsigned int uiSize;       // 0x10
    char cArray14[0x04];
};

// src: PC_PDB_2019 (class ProcessLists: the magic temp effects and their lock)
class ProcessLists
{
public:
    // Calls the functor on every magic temp effect, under the effects' lock.
    template <class F>
    void ForEachMagicTempEffect(F& arFunctor) const
    {
        BSAutoLock<BSSpinLock> kLock(kMagicEffectsLock);
        aMagicEffects.ForEach(arFunctor);
    }

    char cProcessLists00[0x118];
    TempEffectArray aMagicEffects;           // 0x118
    mutable BSSpinLock kMagicEffectsLock;    // 0x130
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue interface
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;         // the process lists

namespace
{
    // Pops the stacked effects that match an effect.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
        {
            if (apEffect && apEffect->GetStackable() && apEffect->GetStackableMatch(pEffect))
                apEffect->Pop();
            return BSContainer::Continue;
        }

        BSTempEffect* pEffect;
    };

    // Updates a temp effect; an effect that has finished is detached, and the stacked effects it matched are popped.
    struct UpdateAndRemoveFunctor
    {
        bool operator()(BSTempEffect* apEffect) const;

        float fTime;
    };
}

// src: PC_PDB_2019 0x140f196a0
bool UpdateAndRemoveFunctor::operator()(BSTempEffect* apEffect) const
{
    bool bRemove = true;
    if (apEffect)
    {
        bRemove = !apEffect->Update(fTime);
        if (bRemove)
        {
            TaskQueueInterface_pInstance->QueueDetachTempEffect(apEffect);

            PopMatchingEffectsFunctor kPopMatching = { apEffect };
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachMagicTempEffect(kPopMatching);
        }
    }
    return bRemove;
}
}   // namespace ns_UpdateAndRemoveFunctor_operator_call

// @f4 0x142aad420  game/ai/ProcessLists.cpp:166
namespace ns_init_bAnimateClothOnDead {
// src: PC_PDB_2019 0x142aad420: bAnimateClothOnDead. One definition, two functions: its dynamic initializer 0x142aad420 and its atexit
// destructor 0x142be4770.
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);
}   // namespace ns_init_bAnimateClothOnDead

// @f4 0x142aad480  game/ai/ProcessLists.cpp:164
// src: PC_PDB_2019 0x142aad480: bAnimateClothOnDown. One definition, two functions: its dynamic initializer 0x142aad480 and its atexit
// destructor 0x142be47b0.
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);

// @f4 0x142aad4e0  game/ai/ProcessLists.cpp:160
namespace ns_init_bAnimateClothOnSitSleep {
// src: PC_PDB_2019 0x142aad4e0: bAnimateClothOnSitSleep. One definition, two functions: its dynamic initializer 0x142aad4e0 and its atexit
// destructor 0x142be47f0.
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);
}   // namespace ns_init_bAnimateClothOnSitSleep

// @f4 0x142aad540  game/ai/ProcessLists.cpp:162
// src: PC_PDB_2019 0x142aad540: bAnimateClothOnSwim. One definition, two functions: its dynamic initializer 0x142aad540 and its atexit
// destructor 0x142be4830.
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);

// @f4 0x142aad5a0  game/ai/ProcessLists.cpp:158
namespace ns_init_bConstantlySwitchClothLOD {
// src: PC_PDB_2019 0x142aad5a0: bConstantlySwitchClothLOD. One definition, two functions: its dynamic initializer 0x142aad5a0 and its atexit
// destructor 0x142be4870.
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);
}   // namespace ns_init_bConstantlySwitchClothLOD

// @f4 0x142aad600  game/ai/ProcessLists.cpp:172
// src: PC_PDB_2019 0x142aad600: bParallelAnimUpdateS. One definition, two functions: its dynamic initializer 0x142aad600 and its atexit
// destructor 0x142be48b0.
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);

// @f4 0x142aad660  game/ai/ProcessLists.cpp:174
namespace ns_init_bRunMiddleLowLevelProcess {
// src: PC_PDB_2019 0x142aad660: bRunMiddleLowLevelProcess. One definition, two functions: its dynamic initializer 0x142aad660 and its atexit
// destructor 0x142be48f0.
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);
}   // namespace ns_init_bRunMiddleLowLevelProcess

// @f4 0x142aad6c0  game/ai/ProcessLists.cpp:168
// src: PC_PDB_2019 0x142aad6c0: bSimulateClothDisable. One definition, two functions: its dynamic initializer 0x142aad6c0 and its atexit
// destructor 0x142be4930.
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);

// @f4 0x142aadac0  game/ai/ProcessLists.cpp:146
namespace ns_init_iLowProcessingMilliseconds {
// src: PC_PDB_2019 0x142aadac0: iLowProcessingMilliseconds. One definition, two functions: its dynamic initializer 0x142aadac0 and its atexit
// destructor 0x142be4b30.
SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
}   // namespace ns_init_iLowProcessingMilliseconds

// @f4 0x142be4770
// src: PC_PDB_2019 0x142aad420: bAnimateClothOnDead. One definition, two functions: its dynamic initializer 0x142aad420 and its atexit
// destructor 0x142be4770.
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);

// @f4 0x142be47b0
namespace ns_atexit_bAnimateClothOnDown {
// src: PC_PDB_2019 0x142aad480: bAnimateClothOnDown. One definition, two functions: its dynamic initializer 0x142aad480 and its atexit
// destructor 0x142be47b0.
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);
}   // namespace ns_atexit_bAnimateClothOnDown

// @f4 0x142be47f0
// src: PC_PDB_2019 0x142aad4e0: bAnimateClothOnSitSleep. One definition, two functions: its dynamic initializer 0x142aad4e0 and its atexit
// destructor 0x142be47f0.
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);

// @f4 0x142be4830
namespace ns_atexit_bAnimateClothOnSwim {
// src: PC_PDB_2019 0x142aad540: bAnimateClothOnSwim. One definition, two functions: its dynamic initializer 0x142aad540 and its atexit
// destructor 0x142be4830.
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);
}   // namespace ns_atexit_bAnimateClothOnSwim

// @f4 0x142be4870
// src: PC_PDB_2019 0x142aad5a0: bConstantlySwitchClothLOD. One definition, two functions: its dynamic initializer 0x142aad5a0 and its atexit
// destructor 0x142be4870.
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);

// @f4 0x142be48b0
namespace ns_atexit_bParallelAnimUpdateS {
// src: PC_PDB_2019 0x142aad600: bParallelAnimUpdateS. One definition, two functions: its dynamic initializer 0x142aad600 and its atexit
// destructor 0x142be48b0.
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);
}   // namespace ns_atexit_bParallelAnimUpdateS

// @f4 0x142be48f0
// src: PC_PDB_2019 0x142aad660: bRunMiddleLowLevelProcess. One definition, two functions: its dynamic initializer 0x142aad660 and its atexit
// destructor 0x142be48f0.
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);

// @f4 0x142be4930
namespace ns_atexit_bSimulateClothDisable {
// src: PC_PDB_2019 0x142aad6c0: bSimulateClothDisable. One definition, two functions: its dynamic initializer 0x142aad6c0 and its atexit
// destructor 0x142be4930.
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);
}   // namespace ns_atexit_bSimulateClothDisable

// @f4 0x142be4a30
// src: PC_PDB_2019 0x142aad8c0: fProcessListsUpdateHighFrameRate. One definition, two functions: its dynamic initializer 0x142aad8c0 and its atexit
// destructor 0x142be4a30.
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);

// @f4 0x142be4a70
// src: PC_PDB_2019 0x142aad930: fProcessListsUpdateLowFrameRate. One definition, two functions: its dynamic initializer 0x142aad930 and its atexit
// destructor 0x142be4a70.
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);

// @f4 0x142be4ab0
// src: PC_PDB_2019 0x142aad9a0: fProcessListsUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142aad9a0 and its atexit
// destructor 0x142be4ab0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);

// @f4 0x142be4af0
// src: PC_PDB_2019 0x142aada10: fProcessListsUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142aada10 and its atexit
// destructor 0x142be4af0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);

// @f4 0x142be4b30
// src: PC_PDB_2019 0x142aadac0: iLowProcessingMilliseconds. One definition, two functions: its dynamic initializer 0x142aadac0 and its atexit
// destructor 0x142be4b30.
SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
