// src: PC_PDB_2019 0x140514d30
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "types/ExtraDataList.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSEquipType.h"


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};



namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();
        long refCount;
        Stack* nextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
        unsigned int count;
        unsigned short flags;
    };

    template<class F>
    BSContainer::ForEachResult ForEachStack(F func) const
    {
        for (Stack* stack = stackData; stack; stack = stack->nextStack)
        {
            if (func(stack) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    TESForm* object;
    Stack* stackData;
};

// BGSInventoryEquipSlots: real game type. Its member template
// ForEachEquipSlotIndex<F>(const F&) const is in the exe (0x140514700 with a
// lambda of this same unit, 0x14041f5b0 with InitWornTorchSlot); InitWornFunctor
// (0x140421a10) builds it on the stack from (stack->flags & 7) as a 4-byte value.
class BGSInventoryEquipSlots
{
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const F& func) const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (slots & (1 << i))
            {
                if (func(i) == BSContainer::kStop)
                    return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }

    unsigned int slots;
};
struct WornText
{
    const BGSInventoryItem* pItem;
    char (*pBuffer)[260];

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        const BGSInventoryItem& item = *pItem;
        char (&buffer)[260] = *pBuffer;
        BGSInventoryEquipSlots worn = { stack.flags & 7u };
        worn.ForEachEquipSlotIndex([&](unsigned int i) -> BSContainer::ForEachResult
        {
            TESForm* object = item.object;
            const BGSEquipSlot* slot = BGSEquipType::GetEquipSlot(BGSObjectInstance(object, stack.extra.pPtr->GetInstanceData()), i);
            if (slot)
            {
                strcat_s(buffer, " - Worn: ");
                strcat_s(buffer, slot->GetFormEditorID());
            }
            else
            {
                strcat_s(buffer, " - Worn");
            }
            return BSContainer::kContinue;
        });
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_1262c53e(const BGSInventoryItem& item, const WornText& arFunctor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem::Stack* stack = item.stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack)
        result = arFunctor(*stack);
    return result;
}

