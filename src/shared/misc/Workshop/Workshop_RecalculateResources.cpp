#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include <intrin.h>

class ActorValueInfo {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ActorValueSingleton {
    uint8_t unk000[0x358];
    ActorValueInfo* pInfo358;
    ActorValueInfo* pInfo360;
    ActorValueInfo* pInfo368;
};

struct DefaultObjects {
    uint8_t unk000[0xc40];
    ActorValueInfo* pKeyword;
};

struct DataCandidate {
    uint8_t unk000[0x16c];
    uint32_t flags;
    uint32_t formType;
    bool TestFlag(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

struct DataIter {
    DataCandidate** p;
    DataIter() : p(0) {}
    explicit DataIter(DataCandidate** q) : p(q) {}
    bool operator!=(const DataIter& o) const { return p != o.p; }
    DataIter& operator++() { ++p; return *this; }
    DataCandidate* operator*() const { return *p; }
};

struct DataHandlerData {
    uint8_t unk000[0x998];
    DataCandidate** candidates;
    uint32_t capacity;
    uint32_t unk9a4;
    uint32_t count;
    DataIter begin() { DataCandidate** p = 0; if (count) p = candidates; return DataIter(p); }
    DataIter end() { if (!count) return DataIter(0); return DataIter(candidates + count); }
};

extern DataHandlerData* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ActorValueInfo* Workshop_WorkshopMissingFoodAVObject_pForm;
extern ActorValueInfo* Workshop_WorkshopMissingWaterAVObject_pForm;
extern ActorValueInfo* Workshop_WorkshopMissingSafetyAVObject_pForm;
extern ActorValueInfo* WorkshopPopulation_DO_pForm;
extern ActorValueInfo* WorkshopPopulationNoBed_DO_pForm;
extern ActorValueInfo* Workshop_ObjectTypeWaterKeyword_DO_pForm;
extern void* Workshop_WorkshopItemKeyword_pForm;

struct NiPtrRef {
    TESObjectREFR* m_pObject;
    NiPtrRef() : m_pObject(0) {}
    NiPtrRef(const NiPtrRef& o) : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPtrRef() { TESObjectREFR* p = m_pObject; if (p) p->DecRefCount(); }
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = this->size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    T* begin() { T* p = static_cast<T*>(this->data); if (!size) p = 0; return p; }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BGSInventoryList {
public:
    uint8_t unk00[0x58];
    uint8_t arInventoryItems[0x20];
    BSReadWriteLock kLock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct RefIter {
    NiPtrRef* p;
    explicit RefIter(NiPtrRef* q) : p(q) {}
    bool operator!=(const RefIter& o) const { return p != o.p; }
    RefIter& operator++() { ++p; return *this; }
    NiPtrRef& operator*() const { return *p; }
};

struct ReadLocker {
    BSReadWriteLock* pLock;
    ReadLocker(BSReadWriteLock* l) : pLock(l) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadLocker() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
};

struct SearchLambda {
    TESObjectREFR* pRef;
};

struct VisitorLambda {
    TESObjectREFR* pRef;
};

struct InventoryLambda {
    ActorValueInfo*& pFirstInfo;
    uint32_t& uiFirst;
    ActorValueInfo*& pSecondInfo;
    uint32_t& uiSecond;
};

struct ContainerLambda {
    void* pScratch;
    InventoryLambda* pInner;
};

__declspec(noalias) int Workshop_lambda_4ff8b408_operator_call(SearchLambda* lambda, DataCandidate* entry);
void ExtraDataList_ForEachLinkedRefChild_RecalculateResourcesLinkedRefChildVisitor(void* extraList, VisitorLambda* visitor, void* keyword);
DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void Workshop_CollectLinkedWorkshopContainers(BSScrapArray<NiPtrRef>* array, bool includeSelf);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(void* array, InventoryLambda* lambda);
void* TESObjectREFR_HasContainer(TESObjectREFR* object);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8b423114(void* container, ContainerLambda* lambda);
ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance();

static inline ActorValueInfo* CastInfo(ActorValueInfo* form, uint8_t expected)
{
    return (form && form->formType == expected) ? form : 0;
}

namespace Workshop {
// src: PC_PDB_2019 0x1401f5d40
void RecalculateResources(TESObjectREFR& arWorkshop)
{
    SearchLambda search = { &arWorkshop };
    DataHandlerData* data = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    DataIter it0 = data->begin();
    DataIter itEnd = data->end();
    DataIter* pit = &it0;
    for (; *pit != itEnd; ++*pit) {
        DataCandidate* entry = **pit;
        if (entry && entry->formType == 9 && !entry->TestFlag(1)) {
            if (!Workshop_lambda_4ff8b408_operator_call(&search, entry))
                break;
        }
    }

    VisitorLambda visitor = { &arWorkshop };
    ExtraDataList_ForEachLinkedRefChild_RecalculateResourcesLinkedRefChildVisitor(arWorkshop.spExtraList.pPtr, &visitor, Workshop_WorkshopItemKeyword_pForm);

    ActorValueInfo* pInfo0 = CastInfo(Workshop_WorkshopMissingFoodAVObject_pForm, 0x62);
    ActorValueInfo* pInfo1 = CastInfo(Workshop_WorkshopMissingWaterAVObject_pForm, 0x62);
    ActorValueInfo* pInfo2 = CastInfo(Workshop_WorkshopMissingSafetyAVObject_pForm, 0x62);
    ActorValueInfo* pInfo3 = CastInfo(WorkshopPopulation_DO_pForm, 0x62);
    ActorValueInfo* pInfo4 = CastInfo(WorkshopPopulationNoBed_DO_pForm, 0x62);
    ActorValueInfo* pfoodKeyword = CastInfo(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->pKeyword, 4);
    ActorValueInfo* pwaterKeyword = CastInfo(Workshop_ObjectTypeWaterKeyword_DO_pForm, 4);

    uint32_t storedFood = 0;
    uint32_t storedWater = 0;
    BSScrapArray<NiPtrRef> sharedcontA;
    Workshop_CollectLinkedWorkshopContainers(&sharedcontA, true);

    RefIter it = RefIter(sharedcontA.begin());
    RefIter finish = RefIter(sharedcontA.end());
    RefIter* pit2 = &it;
    while (*pit2 != finish) {
        TESObjectREFR* pItem = (**pit2).m_pObject;
        if (pItem) pItem->IncRefCount();
        BGSInventoryList* pList = pItem->pInventoryList;
        InventoryLambda args = { pfoodKeyword, storedFood, pwaterKeyword, storedWater };
        if (pList) {
            ReadLocker lock(&pList->kLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(pList->arInventoryItems, &args);
        } else {
            void* container = TESObjectREFR_HasContainer(pItem);
            if (container) {
                ContainerLambda args2 = { BGSInventoryItem_GetScratchItem(), &args };
                TESContainer_ForEachContainerObject_lambda_8b423114(container, &args2);
            }
        }
        if (pItem) pItem->DecRefCount();
        ++*pit2;
    }

    float zero = 0.0f;
    float acc = pInfo3 ? (pInfo0 ? arWorkshop.GetBaseActorValue(*pInfo3) : arWorkshop.GetBaseActorValue(*pInfo3)) : zero;
    float delta;
    if (pInfo4) {
        float other = arWorkshop.GetBaseActorValue(*pInfo4);
        delta = acc - other;
        if (!(delta >= zero)) delta = zero;
    } else {
        delta = zero;
    }

    ActorValueInfo* pAV0 = BSTSingletonImplicit_ActorValue_QInstance()->pInfo358;
    float first = arWorkshop.GetActorValue(*pAV0);
    float partA = delta - (static_cast<float>(storedFood) + first);
    if (pInfo0) {
        if (!(partA >= zero)) partA = zero;
        arWorkshop.SetActorValue(*pInfo0, partA);
    }

    ActorValueInfo* pAV1 = BSTSingletonImplicit_ActorValue_QInstance()->pInfo360;
    float second = arWorkshop.GetActorValue(*pAV1);
    delta = delta - (static_cast<float>(storedWater) + second);
    if (pInfo1) {
        if (!(delta >= zero)) delta = zero;
        arWorkshop.SetActorValue(*pInfo1, delta);
    }

    ActorValueInfo* pAV2 = BSTSingletonImplicit_ActorValue_QInstance()->pInfo368;
    float third = arWorkshop.GetActorValue(*pAV2);
    acc = acc - third;
    if (pInfo2) {
        float clamped = zero;
        if (acc >= zero) clamped = acc;
        arWorkshop.SetActorValue(*pInfo2, clamped);
    }
}

} // namespace Workshop
