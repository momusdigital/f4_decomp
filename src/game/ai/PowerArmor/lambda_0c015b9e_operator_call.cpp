#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "enums/BSContainer.h"

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;       // ActorEquipManager singleton
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];  // the array functor's vtable for a 16-byte inline buffer

// src: PDB 1.10.155  (a form instance's data; BSIntrusiveRefCounted)
struct TBO_InstanceDataVtbl
{
    void (__fastcall *dtr_TBO_InstanceData)(TBO_InstanceData *apInstance, int aiFlags);
};

// src: PDB 1.10.155  TBO_InstanceData
class TBO_InstanceData
{
public:
    TBO_InstanceDataVtbl *__vftable;  // 0x0
    volatile long uiRefCount;         // 0x8
};

// src: PDB 1.10.155  BGSObjectInstance
struct BGSObjectInstance
{
    TESForm *pObject;                 // 0x0
    TBO_InstanceData *spInstanceData; // 0x8
};

// ActorEquipManager::EquipObject  // src: PDB 1.10.155
bool ActorEquipManager_EquipObject(void *apManager, TESForm *apActor, BGSObjectInstance *apInstance, int aiStackID,
                   unsigned int auiNumber, void *apSlot, bool abQueue, bool abForce, bool abPlaySounds,
                   bool abApplyNow, bool abAddToAI);

// BGSObjectInstance::BGSObjectInstance  // src: PDB 1.10.155
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance *apInstance, TESForm *apObject, TBO_InstanceData *apData);

// PowerArmor::IsPowerArmorBattery  // src: PDB 1.10.155
bool PowerArmor_IsPowerArmorBattery(TESForm *apObject);

// `anonymous namespace'::HandleBatteryAddedToEnteringActor  // src: PDB 1.10.155
void HandleBatteryAddedToEnteringActor(TESForm *apObject, void *apExtra);

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Deallocate(void *apAllocator);

// TESForm::ENUM_FORM_ID, the one form type this walk tells apart  // src: CommonLibF4
enum FORM_TYPE
{
    kFormType_ARMO = 0x1d
};

// src: PDB 1.10.155  CALCED_OBJECT, one entry of the container walk
struct CALCED_OBJECT
{
    TESForm *pObject;                       // 0x00
    const char *pOverrideName;              // 0x08
    int iCount;                             // 0x10
    unsigned char containerItemExtra[0x40]; // 0x18
};

// The state a battery transfer carries between the walk's callbacks.
struct BatteryTransfer
{
    TESForm *pEnteringActor;   // 0x00: the actor entering the armor
    int *piBatteryCount;       // 0x08: batteries moved so far
    void **ppTargetContainer;  // 0x10: the container that receives the battery
    void *pBatteryExtra;       // 0x18: the battery's extra data list
};

// src: PDB 1.10.155  TESObjectREFR::RemoveItemData (size 0x48)
struct __declspec(align(16)) RemoveItemData
{
    // BSTSmallArray<unsigned int,4>  // src: PDB 1.10.155
    struct BSTSmallArrayHeapAllocatorCore
    {
        unsigned int uiCapacity : 31;            // 0x00
        unsigned int uiUsingInternalBuffer : 1;  // 0x00:31
        union
        {
            void *pExternal;     // 0x08
            unsigned int uiStack[4];
        };

        BSTSmallArrayHeapAllocatorCore() : uiCapacity(0), uiUsingInternalBuffer(1) {}
    };

    struct StackData : BSTSmallArrayHeapAllocatorCore, BSTArrayBase
    {
        ~StackData()
        {
            if (uiUsingInternalBuffer != 0 || pExternal != nullptr)
            {
                BSTSmallArrayHeapAllocatorCore_Deallocate(this);
                size = 0;
            }
        }
    } stackData;

    TESForm *pObject;      // 0x20
    int iNumber;           // 0x28
    int eReason;           // 0x2c
    void *pOtherContainer; // 0x30
    void *pDropLoc;        // 0x38
    void *pRotate;         // 0x40

    __forceinline explicit RemoveItemData(TESForm *apObject)
        : pObject(apObject), iNumber(1), eReason(0), pOtherContainer(nullptr), pDropLoc(nullptr),
          pRotate(nullptr) {}
};

// src: PDB 1.10.155  BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>
struct ItemStackAllocatorFunctor
{
    const void *pVftable;
    RemoveItemData::StackData *pAllocator;
};

// The reference vtable, cut down to the slot that removes an item from its inventory.
struct ReferenceVTable
{
    void *beforeRemoveItem[109];                                                          // 0x000
    void (*RemoveItem)(void *apReference, void *apRemovedHandle, RemoveItemData *apData);   // 0x368
};

__forceinline const ReferenceVTable &ReferenceVTableOf(const void *apReference)
{
    return **reinterpret_cast<const ReferenceVTable *const *>(apReference);
}

// <lambda_0c015b9e2f523639f2e2c4146b6bb570>::operator()  // src: PC_PDB_2019 0x1409d5b80
int PowerArmor_lambda_0c015b9e_operator_call(const BatteryTransfer &arTransfer, const CALCED_OBJECT &arObject)
{
    if (arObject.pObject != nullptr)
    {
        if (arObject.pObject->cFormType == kFormType_ARMO)
        {
            BGSObjectInstance instance;
            BGSObjectInstance_ctor_TESForm(&instance, arObject.pObject, nullptr);
            ActorEquipManager_EquipObject(reinterpret_cast<void *>(BSTSingletonSDMBase_pinstanceS_ActorEquipManager), arTransfer.pEnteringActor, &instance, 0,
                1u, nullptr, false, false, false, false, false);
            TBO_InstanceData *pInstanceData = instance.spInstanceData;
            if (pInstanceData != nullptr)
            {
                if (_InterlockedDecrement(&pInstanceData->uiRefCount) == 0)
                    pInstanceData->__vftable->dtr_TBO_InstanceData(pInstanceData, 1);
            }
        }
        else if (PowerArmor_IsPowerArmorBattery(arObject.pObject) && *arTransfer.piBatteryCount == 0)
        {
            RemoveItemData data(arObject.pObject);

            ItemStackAllocatorFunctor arFunctor;
            arFunctor.pVftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
            arFunctor.pAllocator = &data.stackData;

            unsigned int uiIndex = data.stackData.AddUninitialized(
                *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(&arFunctor),
                data.stackData.uiCapacity, sizeof(unsigned int));
            if (uiIndex != 0xFFFFFFFFu)
            {
                unsigned int *pElement = (data.stackData.uiUsingInternalBuffer ? data.stackData.uiStack
                    : static_cast<unsigned int *>(data.stackData.pExternal)) + uiIndex;
                if (pElement != nullptr)
                    *pElement = 0;
            }

            data.pOtherContainer = *arTransfer.ppTargetContainer;
            TESForm *pRemovedHandle;
            ReferenceVTableOf(arTransfer.pEnteringActor).RemoveItem(arTransfer.pEnteringActor, &pRemovedHandle,
                &data);
            HandleBatteryAddedToEnteringActor(arObject.pObject, arTransfer.pBatteryExtra);
            ++*arTransfer.piBatteryCount;
        }
    }
    return BSContainer::Continue;
}
