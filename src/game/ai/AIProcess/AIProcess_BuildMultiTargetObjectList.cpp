#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/TESContainer.h"
#include "types/PackageLocation.h"
#include "types/TESFullName.h"

// src: modding community, package object categories
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0x0,
    POTYPE_ACTI = 0x1,
    POTYPE_ARMO = 0x2,
    POTYPE_BOOK = 0x3,
    POTYPE_CONT = 0x4,
    POTYPE_DOOR = 0x5,
    POTYPE_INGR = 0x6,
    POTYPE_LIGH = 0x7,
    POTYPE_MISC = 0x8,
    POTYPE_FLOR = 0x9,
    POTYPE_FURN = 0xA,
    POTYPE_WEAP = 0xB,
    POTYPE_AMMO = 0xC,
    POTYPE_KEYM = 0xD,
    POTYPE_ALCH = 0xE,
    POTYPE_FOOD = 0xF,
    POTYPE_CLOT = 0x10,
    POTYPE_WEAR = 0x11,
    POTYPE_WEAP_NONE = 0x12,
    POTYPE_WEAP_MELEE = 0x13,
    POTYPE_WEAP_RANGED = 0x14,
    POTYPE_SPELL = 0x15,
    POTYPE_SPELL_RANGED = 0x16,
    POTYPE_SPELL_TOUCH = 0x17,
    POTYPE_SPELL_SELF = 0x18,
    POTYPE_ACTOR = 0x19,
    POTYPE_FURN_BED = 0x1A,
    POTYPE_FURN_CHAIR = 0x1B,
    POTYPE_SHOUT = 0x1C
};

// src: PC_PDB_2019 0x140e33a70
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw(); // Q14: no exception cleanup for this call
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw(); // Q14: no exception cleanup for this call


// src: PC_PDB_2019 (class key)
class BGSInventoryItem
{
public:
    class Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};


typedef BSTArrayConstIterator<BGSInventoryItem> InventoryIterator;

// src: modding community, inventory storage and read-write lock
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    ReferenceHandle hOwner;   // 0x74
    BSReadWriteLock RWLock;   // 0x78
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x14000a8a0
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};


// src: RTTI and modding community
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    enum { kInterior = 1 };

    bool IsInterior() const { return (cellFlags & kInterior) != 0; }

    BSSpinLock cellRefLock;
    BSSpinLock grassLock;
    unsigned short cellFlags;
};

// src: PC_PDB_2019 0x140717f60
class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSearchLocation() throw(); // Q14: no exception cleanup for this call
    unsigned int GetSearchLocationRadius(Actor* apActor) throw(); // Q14: no exception cleanup for this call
    TESObjectCELL* GetSearchLocationCell(Actor* apActor) throw(); // Q14: no exception cleanup for this call
    const NiPoint3 GetSearchLocationCoord(Actor* apActor) throw(); // Q14: no exception cleanup for this call
    bool GetAcquireRadius(Actor* apActor, float& afRadius) throw(); // Q14: no exception cleanup for this call
};

// src: PC_PDB_2019 0x1401125e0
class TESDataHandler
{
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPointA, float afRadiusA, const NiPoint3& arPointB, float afRadiusB, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiUserData) throw(); // Q14: no exception cleanup for this call
};

namespace AIProcessPriv
{
bool EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiResults);
}

typedef BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> AcquireResultsArray;
void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(AcquireResultsArray* results, bool freeMemory) throw(); // Q14: no exception cleanup for this call

// src: PC_PDB_2019 0x140e4a020
struct EvaluateForAcquire_Results
{
    EvaluateForAcquire_Results() : pActor(nullptr), pProcess(nullptr), eFormType(POTYPE_NONE), pObjecttoAcquire(nullptr), pFactionToAcquire(nullptr) {}

    ~EvaluateForAcquire_Results() { BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(&resultsA, true); }

    Actor* pActor;   // 0x0
    AIProcess* pProcess;   // 0x8
    PACKAGE_OBJECT_TYPE eFormType;   // 0x10
    TESBoundObject* pObjecttoAcquire;   // 0x18
    TESFaction* pFactionToAcquire;   // 0x20
    AcquireResultsArray resultsA;   // 0x28
};

// src: PC_PDB_2019 0x140e33a70
struct BuildMultiTargetObjectListFunctor
{
    BuildMultiTargetObjectListFunctor(BSSimpleList<ObjectstoAcquire*>& arList, PACKAGE_OBJECT_TYPE aeType, const ReferenceHandle& handle) : rObjectsToAcquireList(arList), eType(aeType), hRef(handle) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) throw(); // Q14: no exception cleanup for this call

    BSSimpleList<ObjectstoAcquire*>& rObjectsToAcquireList;   // 0x0
    PACKAGE_OBJECT_TYPE eType;   // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0xc
};

// src: PC_PDB_2019 0x140e32fb0
struct lambda_d139ecb72b1447dc518c60580302c69a
{
    BGSInventoryItem* ritem;
    BuildMultiTargetObjectListFunctor* arFunctor;
};

void AIProcess_EvaluateOrderAcquireList_High(AIProcess* process, EvaluateForAcquire_Results& results) throw(); // Q14: no exception cleanup for this call
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apProcess) throw(); // Q14: no exception cleanup for this call
TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_d139ecb7(TESContainer* apContainer, const lambda_d139ecb72b1447dc518c60580302c69a& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

extern const float real_7f7fffff;
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance; // src: PC_PDB_2019 0x14371a8f0
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 0x140e2d300
void AIProcess_BuildMultiTargetObjectList(AIProcess* process, Actor* apActor, TESObjectREFR* pref, PACKAGE_OBJECT_TYPE eType)
{
    if (pref != nullptr && pref->pInventoryList != nullptr)
    {
        switch (eType)
        {
        case POTYPE_ARMO:
        case POTYPE_WEAP:
        case POTYPE_CLOT:
        case POTYPE_WEAR:
        case POTYPE_WEAP_MELEE:
        case POTYPE_WEAP_RANGED:
        {
            ReferenceHandle handle;
            if ((pref->m_uiRefCount & 0x3ff) == 0)
                handle = BSUntypedPointerHandle_21_5_hNull;
            else
            {
                const ReferenceHandle createdHandle = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pref);
                handle.iBits = createdHandle.iBits;
            }
            BuildMultiTargetObjectListFunctor buildList(process->ObjectList, eType, handle);
            BGSInventoryList* pInventoryList = pref->pInventoryList;
            if (pInventoryList != nullptr)
            {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pInventoryList->RWLock);
                const BGSInventoryItem* first = nullptr;
                if (pInventoryList->DataA.size != 0)
                    first = static_cast<const BGSInventoryItem*>(pInventoryList->DataA.data);
                const BGSInventoryItem* last = nullptr;
                if (pInventoryList->DataA.size != 0)
                    last = first + pInventoryList->DataA.size;
                InventoryIterator item(first);
                const InventoryIterator end(last);
                for (; item != end; ++item)
                {
                    if (buildList(*item) != BSContainer::kContinue)
                        break;
                }
            }
            else
            {
                TESContainer* pContainer = TESObjectREFR_HasContainer(pref);
                if (pContainer != nullptr)
                {
                    lambda_d139ecb72b1447dc518c60580302c69a kVisit = { &BGSInventoryItem::GetScratchItem(), &buildList };
                    TESContainer_ForEachContainerObject_lambda_d139ecb7(pContainer, kVisit);
                }
            }
            break;
        }
        }
    }
    else if (apActor != nullptr)
    {
        const NiPoint3& aPoint2 = apActor->data.Location;
        TESObjectCELL* pParentCell = apActor->pParentCell;
        NiPoint3 pointB(aPoint2);
        EvaluateForAcquire_Results results;
        results.pActor = apActor;
        results.eFormType = eType;
        float facquireDist = 0.0f;
        TESPackage* pPackage = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(process);
        if (pPackage == nullptr)
            pPackage = process->CurrentPackage.pPackage;
        if (process->CurrentPackage.pPackage->GetPackageSearchLocation() != nullptr)
        {
            unsigned int uiRadius = pPackage->GetSearchLocationRadius(apActor);
            TESObjectCELL* pCell = pPackage->GetSearchLocationCell(apActor);
            pointB = pPackage->GetSearchLocationCoord(apActor);
            if (uiRadius != 0)
                facquireDist = (float)uiRadius;
            else if (pCell->IsInterior())
                facquireDist = real_7f7fffff;
            else
                facquireDist = fAIAcquireObjectDistance.uValue.f;
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(pCell, pointB, facquireDist, pointB, facquireDist, AIProcessPriv::EvaluateReferenceforAcquire, (__int64)&results);
        }
        else
        {
            if (process->CurrentPackage.pPackage == nullptr || !process->CurrentPackage.pPackage->GetAcquireRadius(apActor, facquireDist))
                facquireDist = fAIAcquireObjectDistance.uValue.f;
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(pParentCell, pointB, facquireDist, aPoint2, facquireDist, AIProcessPriv::EvaluateReferenceforAcquire, (__int64)&results);
        }
        if (process->pHigh != nullptr || process->pMiddleHigh != nullptr)
            AIProcess_EvaluateOrderAcquireList_High(process, results);
    }
}
