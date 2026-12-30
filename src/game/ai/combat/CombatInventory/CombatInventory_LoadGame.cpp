// src: PC_PDB_2019 0x1410400f0
// CombatInventory::LoadGame: reads the inventory's ranges, timers, item arrays and equipment from a save.
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "shared/BGSLoadFormData.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BGSSaveFormBuffer.h"
#include "shared/BGSObjectInstance.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/TBO_InstanceData.h"
#include "types/EquipSlotData.h"
#include "types/TESRace.h"
#include "types/CombatInventoryItemDataMap.h"


class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetMinorVersion() const;   // slot 1
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
    bool LoadFormID(unsigned int& arFormID);
    unsigned int LoadVariableSizedValue();
    uint8_t unk08[0x20];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};



template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject);
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // an empty handle

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }

    T* pObject;                                                 // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

template <class T>
class CombatHandlePtr
{
public:
    __forceinline CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        T* p = arProxy.pObject;
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            p = spObject;
        }
        pObject = p;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    uint8_t unk00[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // +0x68
    uint8_t unk6c[0x178 - 0x6c];
    Actor* pCachedAttacker;                                            // +0x178
};

class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatFormObject : public CombatObject
{
};

class CombatInventoryItem : public CombatFormObject
{
public:
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual bool IsValid() const;   // slot 16 (+0x80)
};


template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static T* Load(LoadBuffer* apBuffer);
};


class CombatEquippedItem
{
public:
    NiPointer<CombatInventoryItem> spItem;   // +00
    AITimeStamp EquipTime;                  // +08
    uint32_t pad0c;
};



template <>
class BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    NiPointer<CombatInventoryItem>& operator[](unsigned int i) { return ((NiPointer<CombatInventoryItem>*)data)[i]; }
};

template <>
class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    CombatEquippedItem& operator[](unsigned int i) { return ((CombatEquippedItem*)data)[i]; }
};

template <>
class BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    BGSObjectInstance& operator[](unsigned int i) { return ((BGSObjectInstance*)data)[i]; }
};

template <>
class BSTArray<TESForm*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize)
    {
        if (!auiSize)
        {
            if (data)
                size = 0;
        }
        else if (auiSize != size)
        {
            if (auiSize > capacity)
            {
                bool bOk;
                if (!capacity)
                    bOk = Allocate(auiSize, sizeof(TESForm*));
                else
                    bOk = Reallocate(auiSize, size, 0, 0, sizeof(TESForm*));
                if (!bOk)
                    return false;
            }
        }
        size = auiSize;
        return true;
    }
    TESForm*& operator[](unsigned int i) { return ((TESForm**)data)[i]; }
};

class CombatEquipment
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);
    uint8_t unk00[0x30];
};


template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

void CombatFlagsT_short_LoadGame(CombatFlagsT<short>* apFlags, BGSLoadFormBuffer* apBuffer);   // CombatFlagsT<short>::LoadGame
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);                                  // TESForm::GetFormByNumericID

class CombatInventory
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    CombatController* pCombatController;                                          // +0x000
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];   // +0x008
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;          // +0x0b0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;                 // +0x0c8
    const BSTArray<EquipSlotData, BSTArrayHeapAllocator>* pEquipSlotArray;        // +0x0e0
    CombatInventoryItemDataMap ItemDataMap;                                       // +0x0e8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;     // +0x118
    CombatEquipment DesiredEquipment;                                             // +0x130
    CombatEquipment CurrentEquipment;                                             // +0x160
    BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;        // +0x190
    AITimer UpdateTimer;                                                          // +0x1a8
    float fMaxRange;                        // +0x1b0
    float fOptimalMinRange;                 // +0x1b4
    float fOptimalMaxRange;                 // +0x1b8
    float fActorExtents;                    // +0x1bc
    float fActorCollisionExtents;           // +0x1c0
    float fEffectiveDistanceMin;            // +0x1c4
    float fEffectiveDistanceMax;            // +0x1c8
    float fMaximumOffensiveRange;           // +0x1cc
    float fMaximumOptimalOffensiveRange;    // +0x1d0
    float fMinimumRange;                    // +0x1d4
    float fOptimalRangeMult;                // +0x1d8
    float fDetectionRange;                  // +0x1dc
    unsigned int uiItemRestrictions;        // +0x1e0
    unsigned short usAvailableEquipSlots;   // +0x1e4
    unsigned short usDefaultEquipmentSlots; // +0x1e6
    CombatFlagsT<short> Flags;              // +0x1e8
    uint16_t pad1ea;
    BSReadWriteLock Lock;                   // +0x1ec
};

void AITimer_LoadGame(AITimer* apTimer, BGSLoadGameBuffer* apBuffer);          // AITimer::LoadGame
void AITimeStamp_LoadGame(AITimeStamp* apStamp, BGSLoadGameBuffer* apBuffer);      // AITimeStamp::LoadGame

void CombatInventory::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)  // src: PC_PDB_2019 0x1410400f0
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    Actor* __restrict pAttacker = spattacker;
    pEquipSlotArray = &pAttacker->pRace->EquipSlotArray;

    apLoadGameBuffer->LoadDataEndian(&fMaxRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fOptimalMinRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fOptimalMaxRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fActorExtents, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fActorCollisionExtents, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveDistanceMin, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveDistanceMax, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMaximumOffensiveRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMaximumOptimalOffensiveRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMinimumRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fOptimalRangeMult, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDetectionRange, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&uiItemRestrictions, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&usAvailableEquipSlots, 2, 2);
    if (apLoadGameBuffer->GetMinorVersion() >= 0x33)
        apLoadGameBuffer->LoadDataEndian(&usDefaultEquipmentSlots, 2, 2);
    AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
    CombatFlagsT_short_LoadGame(&Flags, apLoadGameBuffer);

    for (unsigned int uiArray = 0; uiArray < 7; ++uiArray)
    {
        unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        InventoryArray[uiArray].SetSize(uiCount);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            NiPointer<CombatInventoryItem>& rItem = InventoryArray[uiArray][i];
            rItem = static_cast<CombatInventoryItem*>(
                CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
            if (!rItem->IsValid())
            {
                InventoryArray[uiArray].Remove(i, 1);
                --uiCount;
                --i;
            }
        }
    }

    DesiredEquipment.LoadGame(apLoadGameBuffer);
    CurrentEquipment.LoadGame(apLoadGameBuffer);

    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    EquippedItemArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        CombatEquippedItem& rItem = EquippedItemArray[i];
        rItem.spItem = static_cast<CombatInventoryItem*>(
            CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        AITimeStamp_LoadGame(&rItem.EquipTime, apLoadGameBuffer);
    }

    uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    PrimaryItemArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        PrimaryItemArray[i].LoadGame(apLoadGameBuffer);

    uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    SecondaryItemArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        TESForm*& rForm = SecondaryItemArray[i];
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        rForm = TESForm_GetFormByNumericID(uiFormID);
    }

    ItemDataMap.LoadGame(apLoadGameBuffer);

    uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    DefaultEquipmentArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        DefaultEquipmentArray[i].LoadGame(apLoadGameBuffer);
}
