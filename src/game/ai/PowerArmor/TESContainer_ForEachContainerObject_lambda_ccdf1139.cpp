#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>
#include "Actor.h"
#include "shared/TESLeveledList.h"
#include "types/ExtraDataList.h"
#include "types/ContainerItemExtra.h"
#include "enums/BSContainer.h"

// The two vtables a scrap array's allocator functor switches between.  // src: RTTI
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor::`vftable'
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;        // ActorEquipManager singleton instance

class TESGlobal;

// ---- the types this container walk touches  // src: PDB 1.10.155 ----


// The keyword-chance list of an instance filter: a scrap array of (keyword, chance) pairs.
struct KeywordChanceArray   // BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>
{
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18
};

// The level and tier filter a leveled list applies to one entry, 0x28 bytes.
struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;        // 0x00
    unsigned char cTierStartLevel;       // 0x04
    unsigned char cAltLevelsPerTier;     // 0x05
    bool bEpic;                          // 0x06
    KeywordChanceArray KeywordChanceA;   // 0x08
};

// One entry of the list a leveled list calculates, 0x58 bytes.
struct CALCED_OBJECT
{
    TESForm* pObject;                 // 0x00
    const char* pOverrideName;        // 0x08
    int iCount;                       // 0x10
    ContainerItemExtra ItemExtra;     // 0x18
    INSTANCE_FILTER InstanceFilter;   // 0x30
};

// Walks the objects a leveled list calculated.
class CalcedObjectIterator
{
public:
    explicit CalcedObjectIterator(CALCED_OBJECT* apCurrent) : pCurrent(apCurrent) {}
    CalcedObjectIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const CalcedObjectIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    CALCED_OBJECT& operator*() const { return *pCurrent; }

    CALCED_OBJECT* pCurrent;
};

// BSTArrayBase::~BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// ContainerItemExtra::~ContainerItemExtra
void ContainerItemExtra_dtor(ContainerItemExtra* apExtra);

// CALCED_OBJECT::~CALCED_OBJECT, as the game inlines it (its deleting destructor 0x14014b8a0 holds the same body)
inline void DestroyCalcedObject(CALCED_OBJECT* apObject)
{
    KeywordChanceArray* pChances = &apObject->InstanceFilter.KeywordChanceA;
    if (pChances->allocator.data != nullptr)
    {
        pChances->allocator.Deallocate();
        pChances->base.size = 0;
    }
    BSTArrayBase_dtor(&pChances->base);
    ContainerItemExtra_dtor(&apObject->ItemExtra);
}

// The scrap array a leveled list fills with the objects it calculates.
struct CalcedObjectArray   // BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>
{
    CALCED_OBJECT* QBuffer() const { return static_cast<CALCED_OBJECT*>(allocator.data); }

    CalcedObjectIterator begin() const
    {
        CALCED_OBJECT* pFirst = QBuffer();
        if (base.size == 0)
            pFirst = nullptr;
        return CalcedObjectIterator(pFirst);
    }
    CalcedObjectIterator end() const
    {
        CALCED_OBJECT* pLast;
        if (base.size == 0)
            pLast = nullptr;
        else
            pLast = QBuffer() + base.size;
        return CalcedObjectIterator(pLast);
    }


    // BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems  0x14014bcb0 (its kept copy matches this body)
    void DestructItems(unsigned int auiIndex, unsigned int auiCount)
    {
        CALCED_OBJECT* pCalced = static_cast<CALCED_OBJECT*>(allocator.data) + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
        {
            DestroyCalcedObject(pCalced);
            ++pCalced;
        }
    }

    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18
};


// A leveled item: its leveled list follows the bound object at 0x68.
struct TESLevItem : TESForm
{
    char unknown20[0x48];
    TESLeveledList leveledList;   // 0x68
};

// One entry of a container's object list.
struct ContainerObject
{
    int i_count;                      // 0x00
    TESForm* pObj;                    // 0x08
    ContainerItemExtra* pItemExtra;   // 0x10
};

// What a container walk does with every entry, the captures of PowerArmor::SwitchToPowerArmor's lambda.
struct ContainerWalkFunc
{
    Actor* arWearer;                  // 0x00
    unsigned int* uibatteryCount;     // 0x08
    void** apArmorFurniture;          // 0x10
    ExtraDataList* spnewArmorExtra;   // 0x18
};

// The per-object callback the walk hands to its leveled-list update.
struct BatteryTransfer
{
    Actor* pEnteringActor;         // 0x00
    unsigned int* piBatteryCount;  // 0x08
    void** ppTargetContainer;      // 0x10
    ExtraDataList* pBatteryExtra;  // 0x18
};

// A form instance's data, intrusively counted.
class TBO_InstanceData;

class TBO_InstanceDataVtbl
{
public:
    void (*dtr_TBO_InstanceData)(TBO_InstanceData* apInstance, int aiFlags);   // 0x00
};

class TBO_InstanceData
{
public:
    TBO_InstanceDataVtbl* pVftable;   // 0x00
    volatile long iRefCount;          // 0x08
};

// A form together with the instance data it is held with.
struct BGSObjectInstance
{
    TESForm* pObject;                 // 0x00
    TBO_InstanceData* spInstanceData; // 0x08
};

// The functor that lets a scrap array grow its block.
struct ScrapAllocatorFunctor
{
    const void* pVftable;               // 0x00
    BSScrapArrayAllocator* pAllocator;  // 0x08
};

// ---- the engine functions this walk calls, by their addresses ----

// BSTArrayBase::BSTArrayBase
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// TESObjectREFR::GetCalcLevel
unsigned short TESObjectREFR_GetCalcLevel_bool(Actor* apReference, bool abIgnoreLevelOverride);

// TESLeveledList::CalculateCurrentFormList
void TESLeveledList_CalculateCurrentFormList(TESLeveledList* apLeveledList, unsigned short ausLevel, unsigned short auiCount,
    CalcedObjectArray* apCalcedObjects, int aeAllBelowForce, bool abClampToPlayer,
    const INSTANCE_FILTER* apInstanceFilter, const char* apOverrideName);

// TESObjectREFR::AddCalcedObjectsToInventory
void TESObjectREFR_AddCalcedObjectsToInventory(Actor* apReference, CalcedObjectArray* apCalcedObjects, bool abReport,
    const void* apExtraLists);

// TESObjectREFR::AddInventoryItem
void TESObjectREFR_AddInventoryItem(Actor* apReference, TESForm* apItem,
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& aspExtra, size_t auiCount,
    const void* apUnusedA, const void* apUnusedB, const void* apUnusedC);

// BGSObjectInstance::BGSObjectInstance
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apInstance, TESForm* apObject, TBO_InstanceData* apData);

// ActorEquipManager::EquipObject
bool ActorEquipManager_EquipObject(void* apManager, Actor* apActor, BGSObjectInstance* apInstance, int aiStackID,
    unsigned int auiNumber, void* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
    bool abAddToAI);

// PowerArmor::IsPowerArmorBattery
bool PowerArmor_IsPowerArmorBattery(TESForm* apObject);

// `anonymous namespace'::HandleBatteryAddedToEnteringActor
void HandleBatteryAddedToEnteringActor(TESForm* apObject, ExtraDataList* apExtra);

// <lambda_0c015b9e2f523639f2e2c4146b6bb570>::operator()
int PowerArmor_lambda_0c015b9e_operator_call(const BatteryTransfer& arTransfer, const CALCED_OBJECT& arObject);

// ---- the container ----

// src: PDB 1.10.155  TESContainer : BaseFormComponent
class TESContainer : public BaseFormComponent
{
public:
    // BSContainer::ForEachResult ForEachContainerObject<lambda>(const lambda&)
    unsigned int ForEachContainerObject(const ContainerWalkFunc& arFunc);

    ContainerObject** pContainerObjectsA;   // 0x08
    unsigned int uiNumContainerObjects;     // 0x10
};

// src: PC_PDB_2019 0x1409d9b10
// Walks every object the container holds and lets the callback act on it: leveled items get their list
// calculated and added to the wearer, books are equipped, and the first power armor battery is recorded.
unsigned int TESContainer::ForEachContainerObject(const ContainerWalkFunc& arFunc)
{
    const unsigned char cFormTypeLeveledItem = 0x38;   // kFormType_LeveledItem
    const unsigned char cFormTypeBook = 0x1d;          // kFormType_Book

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pEntry = pContainerObjectsA[i];
        if (pEntry == nullptr)
            continue;

        if (pEntry->pObj == nullptr)
            continue;

        if (pEntry->pObj->cFormType == cFormTypeLeveledItem)
        {
            unsigned short usLevel = TESObjectREFR_GetCalcLevel_bool(arFunc.arWearer, false);
            TESLevItem* pLevItem = static_cast<TESLevItem*>(pEntry->pObj);

            CalcedObjectArray arOutCont;
            BSTArrayBase_ctor(&arOutCont.base);

            ScrapAllocatorFunctor arFunctor;
            arFunctor.pVftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            arFunctor.pAllocator = &arOutCont.allocator;
            arOutCont.base.InitialReserve(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor), 16,
                sizeof(CALCED_OBJECT));
            arFunctor.pVftable = BSTArrayBase_IAllocatorFunctor_vftable;

            TESLeveledList_CalculateCurrentFormList(&pLevItem->leveledList, usLevel, 1, &arOutCont, 0, true,
                nullptr, nullptr);
            TESObjectREFR_AddCalcedObjectsToInventory(arFunc.arWearer, &arOutCont, true, nullptr);

            BatteryTransfer arTransfer;
            arTransfer.pEnteringActor = arFunc.arWearer;
            arTransfer.piBatteryCount = arFunc.uibatteryCount;
            arTransfer.ppTargetContainer = arFunc.apArmorFurniture;
            arTransfer.pBatteryExtra = arFunc.spnewArmorExtra;

            CalcedObjectIterator it = arOutCont.begin();
            CalcedObjectIterator last = arOutCont.end();
            CalcedObjectIterator* p = &it;
            for (; *p != last; ++*p)
            {
                if (PowerArmor_lambda_0c015b9e_operator_call(arTransfer, **p) != 1)
                    break;
            }

            // release the calculated list and every keyword list it holds
            if (arOutCont.allocator.data != nullptr)
            {

                arOutCont.DestructItems(0, arOutCont.base.size);
                arOutCont.allocator.Deallocate();
                arOutCont.base.size = 0;
            }
            BSTArrayBase_dtor(&arOutCont.base);
        }
        else if (pEntry->pObj->cFormType == cFormTypeBook)
        {
            BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra;
            aspExtra.pPtr = nullptr;
            TESObjectREFR_AddInventoryItem(arFunc.arWearer, pEntry->pObj, aspExtra, 1u, nullptr, nullptr, nullptr);

            BGSObjectInstance instance;
            BGSObjectInstance_ctor_TESForm(&instance, pEntry->pObj, nullptr);
            ActorEquipManager_EquipObject(reinterpret_cast<void*>(BSTSingletonSDMBase_pinstanceS_ActorEquipManager), arFunc.arWearer, &instance, 0, 1u, nullptr,
                false, false, false, false, false);

            TBO_InstanceData* pInstanceData = instance.spInstanceData;
            if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->iRefCount) == 0)
                pInstanceData->pVftable->dtr_TBO_InstanceData(pInstanceData, 1);
        }
        else if (PowerArmor_IsPowerArmorBattery(pEntry->pObj) && *arFunc.uibatteryCount == 0)
        {
            HandleBatteryAddedToEnteringActor(pEntry->pObj, arFunc.spnewArmorExtra);
            ++*arFunc.uibatteryCount;
        }
    }
    return BSContainer::Continue;
}
