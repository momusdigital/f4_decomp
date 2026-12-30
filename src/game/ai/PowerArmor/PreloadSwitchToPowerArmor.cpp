#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/TESModel.h"
#include "SEX.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "NiPointer.h"
#include "types/BGSInventoryItem.h"

// src: PDB 1.10.155 for every type, member and local name below unless tagged otherwise

class ActorValueInfo;
class TESBoundObject;
class TESRace;


enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1
    };
}

// BSReadWriteLock members (bound by address)
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // BSReadWriteLock::LockForRead
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockWrite



typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;


template <class T, class Allocator>
BSTArrayConstIterator<T> begin(const BSTArray<T, Allocator>& arArray)
{
    const T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<const T*>(arArray.data);
    return BSTArrayConstIterator<T>(pFirst);
}

template <class T, class Allocator>
BSTArrayConstIterator<T> end(const BSTArray<T, Allocator>& arArray)
{
    const T* pLast;
    if (!arArray.size)
        pLast = 0;
    else
        pLast = static_cast<const T*>(arArray.data) + arArray.size;
    return BSTArrayConstIterator<T>(pLast);
}

template <class T, class Allocator, class F>
void ForEachElement(const BSTArray<T, Allocator>& array, F& functor)   // src: reasoned
{
    for (const T& element : array) {
        if (functor(element) != BSContainer::FER_CONTINUE)
            break;
    }
}

class QueuedFile
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abInitial);
    virtual ~QueuedFile();
    void QueueMe();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    unsigned char pad_0008[0x28];
    volatile long iRefCount;   // 0x30
    unsigned char pad_0034[0x2c];
};


namespace TESModelDB
{
    class TESQueuedHandles : public QueuedFile
    {
    };
}

template <class T>
class BSTSmartPointerGamebryoRefCount
{
public:
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) { apObject->DecRefCount(); }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent, IO_TASK_PRIORITY aePriority) : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection.pPtr)
            spCollection.pPtr->QueueMe();
    }

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class BSExtraData
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char ucType;
};

class ExtraPowerArmorPreload : public BSExtraData
{
public:
    ExtraPowerArmorPreload();

    NiPointer<QueuedFile> spPreloadedPowerArmorData;
    bool bPostProcessed;
};

class ExtraAnimGraphPreload : public BSExtraData
{
public:
    ExtraAnimGraphPreload(TESRace* apRace);
    bool LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture);

    unsigned char pad_0018[0x150];
};

class BaseExtraList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};


class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    void CreateFurnitureEntryData(const IKeywordFormBase& arFurniture, QueuedFile& arQueuedFile);
    void AddExtra(BSExtraData* apExtra)   // src: reasoned
    {
        BSAutoWriteLock lock(ExtraRWLock);
        ExtraData.AddExtra(apExtra);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class TESObjectARMO
{
public:
    class ArmorAddon
    {
    public:
        unsigned short usIndex;
        class TESObjectARMA* pArmorAddon;
    };

    unsigned char pad_0000[0x2a8];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;   // 0x2a8
};

class BGSBodyPart
{
public:
    unsigned char pad_0000[0x100];
    const ActorValueInfo* pActorValue;   // 0x100 (Data.pActorValue)
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;

    unsigned char pad_0000[0x60];
    TESObjectARMO* pFormSkin;   // 0x60 (BGSSkinForm)
};


class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    unsigned int hOwner;   // 0x74
    BSReadWriteLock RWLock;   // 0x78
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            char bPrepareAfterLoad : 1;
            char bFaceGenModel : 1;
            char bUseErrorMarker : 1;
            char bPerformProcess : 1;
            char bCreateFadeNode : 1;
            char bLoadTextures : 1;
        };
    };
}

class ModelLoader
{
public:
    struct BoundObjectInfo
    {
        BoundObjectInfo(TESBoundObject* apObject, TESObjectREFR* apRef, bool abUseFirstPersonModelIfAvailable);

        TESModel* pTESModel;
        ENUM_LOD_MULT eLODFadeMult;
        bool bUseFirstPersonModelIfAvailable;
    };

    unsigned int SetTextureLoadLevel(unsigned int auiLevel);
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

namespace PreloadPowerArmor
{
    void NotifyOfPreloadPowerArmor();
}

unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afDistanceMult);

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;                 // TESObjectREFR::pPlayerRefr
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;                   // ModelLoader singleton instance
extern __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;   // current texture load level of this thread

SEX Actor_GetSex(const Actor* apActor);   // Actor::GetSex

namespace
{
    void UnloadPowerArmorPreloadData(Actor& arWearer);

    class QueueAddonsFunctor
    {
    public:
        QueueAddonsFunctor(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueuedModel, SEX aeSex, bool abPlayer)
            : rQueuedModel(arQueuedModel), eSex(aeSex), bPlayer(abPlayer) {}
        BSContainer::ForEachResult operator()(const TESObjectARMO::ArmorAddon& arAddon);

        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& rQueuedModel;
        SEX eSex;
        bool bPlayer;
    };

    class FindPowerArmorUnwearablesConditionFunctor
    {
    public:
        FindPowerArmorUnwearablesConditionFunctor(Actor* apActor, const ActorValueInfo* apCondition)
            : pCondition(apCondition), pActor(apActor), bNot(false) {}
        ~FindPowerArmorUnwearablesConditionFunctor()
        {
            if (FoundDataA.QBuffer()) {
                FoundDataA.Deallocate();
                FoundDataA.size = 0;
            }
        }

        const ActorValueInfo* pCondition;
        Actor* pActor;
        BSTArray<TESBoundObject*, BSScrapArrayAllocator> FoundDataA;
        bool bNot;
    };

    // Closure of the inventory visitor: checks whether the furniture holds the helmet and queues its models.
    struct InventoryItemClosure   // src: reasoned
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>* pQueuedModel;
        BSModelDB::DBTraits::ArgsType* pArgs;
        Actor* pWearer;
        const ActorValueInfo** ppHeadCondition;
        bool* pbHelmetInFurniture;
    };

    // Closure that queues the addons of each unwearable item found.
    struct QueueUnwearableClosure   // src: reasoned
    {
        QueueAddonsFunctor* pQueueFunctor;
    };

    // Actor value that tracks the condition of the wearer's head.
    inline const ActorValueInfo* GetHeadCondition(const Actor& arActor)   // src: reasoned
    {
        const BGSBodyPart* pHead = arActor.pRace->GetBodyPartData() ? arActor.pRace->GetBodyPartData()->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD_1) : 0;
        if (pHead)
            return pHead->pActorValue;
        return 0;
    }

    template <class F>
    void QueueAddons(const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apModelArray, F& arFunctor)   // src: reasoned
    {
        if (apModelArray)
            ForEachElement(*apModelArray, arFunctor);
    }
}

BSContainer::ForEachResult PowerArmor_lambda_0d312ab5_operator_call(InventoryItemClosure* apClosure, const BGSInventoryItem& arItem);
void TESObjectREFR_ForEachEquippedItem_FindPowerArmorUnwearablesConditionFunctor(const TESObjectREFR* apRef, FindPowerArmorUnwearablesConditionFunctor& arFunctor);   // TESObjectREFR::ForEachEquippedItem
void BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc(BSTArray<TESBoundObject*, BSScrapArrayAllocator>* apArray, QueueUnwearableClosure& arFunctor);   // BSTArray::ForEach

inline BSContainer::ForEachResult InventoryItemClosure::operator()(const BGSInventoryItem& arItem)
{
    return PowerArmor_lambda_0d312ab5_operator_call(this, arItem);
}

namespace
{
    // src: PC_PDB_2019 0x1409d40d0
    void PreloadSwitchToPowerArmor(Actor& arWearer, TESObjectARMO& arArmorToPreload, TESObjectREFR& arArmorFurniture)
    {
        PreloadPowerArmor::NotifyOfPreloadPowerArmor();
        UnloadPowerArmorPreloadData(arWearer);
        TESRace* apRace = PowerArmor::GetPowerArmorRace();
        if (apRace) {
            ExtraPowerArmorPreload* pPreload = new ExtraPowerArmorPreload;
            ExtraAnimGraphPreload* pAnimPreload = 0;
            pPreload->spPreloadedPowerArmorData = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);

            BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModel(pPreload->spPreloadedPowerArmorData, IO_TASK_PRIORITY_CRITICAL);
            QueueAddonsFunctor queueAddonsFunctor(queuedModel, Actor_GetSex(&arWearer), &arWearer == TESObjectREFR_pPlayerRefr);
            const IKeywordFormBase* pFurnitureKeywords = &arArmorFurniture;
            arWearer.spExtraList.pPtr->CreateFurnitureEntryData(*pFurnitureKeywords, *pPreload->spPreloadedPowerArmorData);

            if (apRace->pFormSkin)
                QueueAddons(&apRace->pFormSkin->ModelArray, queueAddonsFunctor);
            if (arWearer.pRace->pFormSkin)
                QueueAddons(&arWearer.pRace->pFormSkin->ModelArray, queueAddonsFunctor);
            QueueAddons(&arArmorToPreload.ModelArray, queueAddonsFunctor);

            unsigned int uiOldLoadLevel = ModelLoader_uiTextureLoadLevel;
            unsigned int uiLoadLevel = GetDesiredDegradeLevel(arArmorFurniture.data.Location, 0.0f);
            BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(uiLoadLevel);
            ModelLoader::BoundObjectInfo info(arArmorFurniture.data.pObjectReference, &arArmorFurniture, false);
            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = info.eLODFadeMult;
            args.uiLoadLevel = uiLoadLevel;
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;
            bool bhelmetInFurniture = false;

            const ActorValueInfo* pheadCondition = GetHeadCondition(arWearer);

            BGSInventoryList* pInventoryList = arArmorFurniture.pInventoryList;
            if (pInventoryList && pInventoryList->DataA.size != 0) {
                InventoryItemClosure functor = { &queuedModel, &args, &arWearer, &pheadCondition, &bhelmetInFurniture };
                BSAutoReadLock lock(pInventoryList->RWLock);
                ForEachElement(pInventoryList->DataA, functor);
            }

            if (!bhelmetInFurniture) {
                FindPowerArmorUnwearablesConditionFunctor collectUnwearablesFunc(&arWearer, pheadCondition);
                TESObjectREFR_ForEachEquippedItem_FindPowerArmorUnwearablesConditionFunctor(&arWearer, collectUnwearablesFunc);
                QueueUnwearableClosure functor = { &queueAddonsFunctor };
                BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc(&collectUnwearablesFunc.FoundDataA, functor);
            }

            BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(uiOldLoadLevel);

            pAnimPreload = new ExtraAnimGraphPreload(apRace);
            pAnimPreload->LoadAnimGraphs(arWearer, 0);
            arWearer.spExtraList.pPtr->AddExtra(pPreload);
            arWearer.spExtraList.pPtr->AddExtra(pAnimPreload);
        }
    }
}
