// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a98c50  shared/misc/BGSInventoryItem.h:256
// src: PC_PDB_2019 0x140a98c50

class TESBoundObject;
class ExtraDataList;
class TESForm;

float ExtraDataList_GetHealthPerc(ExtraDataList* apExtraData);    // ExtraDataList::GetHealthPerc
bool PowerArmor_IsPowerArmorBattery(const TESBoundObject* apObject); // PowerArmor::IsPowerArmorBattery
extern float PowerArmor_fNewBatteryCapacity_uValue_str;                         // a full charge, 100.0f

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPointer; }

    T* pPointer;
};

namespace
{
    class HealthiestBatteryCollector;
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        TESBoundObject* pObject;        // 0x00
        TESForm* pOwner;                // 0x08
        Stack* pNext;                   // 0x10
        ExtraDataList* pExtraData;      // 0x18
    };

    TESBoundObject* pObject;            // 0x00
    BSTSmartPointer<Stack> spStackData; // 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor& arFunctor) const;
};

namespace
{
    // Keeps the charged power armor battery with the most charge, and stops the walk
    // once a fully charged one has been found.
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
        {
            const TESBoundObject* pObject = pItem->pObject;
            if (PowerArmor_IsPowerArmorBattery(pObject))
            {
                float fHealth = ExtraDataList_GetHealthPerc(arStack.pExtraData);
                if (fHealth < 0.0f)
                    fHealth = PowerArmor_fNewBatteryCapacity_uValue_str;

                if (fHealth > fBestHealth)
                {
                    pBestObject = pItem->pObject;
                    fBestHealth = fHealth;
                    uiBestIndex = uiIndex;
                }
            }

            ++uiIndex;
            return fBestHealth < PowerArmor_fNewBatteryCapacity_uValue_str ? BSContainer::kContinue : BSContainer::kStop;
        }

        const TESBoundObject* pBestObject;  // 0x00
        uint32_t uiBestIndex;               // 0x08
        const BGSInventoryItem* pItem;      // 0x10
        float fBestHealth;                  // 0x18
        uint32_t uiIndex;                   // 0x1c
    };
}

template <class Functor>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack(Functor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;

    const Stack* pStack = spStackData.get();
    do
    {
        if (pStack == NULL)
            break;

        eResult = arFunctor(*pStack);
        pStack = pStack->pNext;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>(HealthiestBatteryCollector& arFunctor) const;
