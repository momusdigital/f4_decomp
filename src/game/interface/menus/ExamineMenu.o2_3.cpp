// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "TESForm.h"

// @f4 0x140b26a80  game/interface/menus/ExamineMenu.cpp:3490
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <class FirstType, class SecondType>
struct BSTTuple;

namespace BGSTypedFormValuePair
{
    union SharedVal;

    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

class TESBoundObject : public TESForm
{
public:
    uint8_t unk20[0x48];
};

class TESObjectMISC : public TESBoundObject
{
public:
    uint8_t unk68[0xF0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;
    unsigned char* pDisplayIndexA;
};

class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        const Stack* QNext() const { return pNextStack; }
        unsigned int QCount() const { return uiCount; }

        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ForEachStack(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const Stack* pStack = pStackData; result == BSContainer::Continue && pStack; pStack = pStack->QNext())
            result = arFunctor(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Closure of the nested inventory-item lambda in ExamineMenu::CreateAutoBuildArray.
class lambda_5fbeff62ef068090e7eb59983bd11f4a
{
public:
    lambda_5fbeff62ef068090e7eb59983bd11f4a(TESForm*& arForm, unsigned int& arTotal)
        : apForm(arForm), uitotal(arTotal)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    TESForm*& apForm;
    unsigned int& uitotal;

private:
    lambda_5fbeff62ef068090e7eb59983bd11f4a& operator=(const lambda_5fbeff62ef068090e7eb59983bd11f4a&);
};

// src: PC_PDB_2019 0x140b26a80
BSContainer::ForEachResult lambda_5fbeff62ef068090e7eb59983bd11f4a::operator()(const BGSInventoryItem& arItem) const
{
    if (arItem.pObject)
    {
        if (arItem.pObject->cFormType == 0x23 && apForm->cFormType == 0x8)
        {
            // Q14: named local breaks rcx argument-register preference back-propagation onto arItem.pObject.
            BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentData =
                static_cast<TESObjectMISC*>(arItem.pObject)->pComponentDataA;
            unsigned int uiValue = BGSTypedFormValuePair::GetFormValue(pComponentData, apForm);
            if (uiValue)
            {
                unsigned int itemCount = 0;
                arItem.ForEachStack([&itemCount](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult {
                    itemCount += arStack.QCount();
                    return BSContainer::Continue;
                });
                uitotal += itemCount * uiValue;
            }
        }
        else if (arItem.pObject == apForm)
        {
            unsigned int& rTotal = uitotal;
            arItem.ForEachStack([&rTotal](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult {
                rTotal += arStack.QCount();
                return BSContainer::Continue;
            });
        }
    }
    return BSContainer::Continue;
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
