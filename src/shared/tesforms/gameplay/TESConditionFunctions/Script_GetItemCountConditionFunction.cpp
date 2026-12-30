#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSStoryEvent.h"
#include "types/TESContainer.h"

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

class TESQuest;
namespace BGSMod { namespace Template {
    class Item;
}}


// Condition check parameters.  src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// Engine console log singleton.  src: PC_PDB_2019
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

// One item entry in BGSInventoryList.  src: PC_PDB_2019
class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

// Const iterator over a BSTArray.  src: PC_PDB_2019
template <class T>
class ItemConstIterator {
public:
    explicit ItemConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    const T& operator*() const { return *pCurrent; }
    ItemConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const ItemConstIterator& arRHS) const { return pCurrent != arRHS.pCurrent; }

    const T* pCurrent;
};

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> stand-in.  src: PC_PDB_2019
class InventoryItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BGSInventoryItem* QBuffer() const {
        return size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data);
    }
    const BGSInventoryItem* QEnd() const {
        return size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data) + size;
    }

    // Q14: constructing ItemConstIterator directly from QBuffer()/QEnd() keeps the original loop register assignment
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        ItemConstIterator<BGSInventoryItem> it(QBuffer());
        ItemConstIterator<BGSInventoryItem> last(QEnd());
        for (; it != last; ++it) {
            if (arFunctor(*it) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// Inventory list attached to a TESObjectREFR.  src: PC_PDB_2019
class BGSInventoryList {
public:
    template <class Functor>
    void ForEach(Functor& arFunctor) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        DataA.ForEach(arFunctor);
    }

    unsigned __int64 unk00;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    InventoryItemArray DataA;
    float fCachedWeight;
    unsigned int hOwner;
    mutable BSReadWriteLock RWLock;
};

// BSScrapArray<TESBoundObject*> stand-in.  src: PC_PDB_2019
class BoundObjectScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BoundObjectScrapArray() {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }

    unsigned int GetIndex(TESBoundObject* apObject) const {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<TESBoundObject**>(data)[i] == apObject)
                uiIndex = i;
        }
        return uiIndex;
    }
};

namespace {

// Functor summing matching inventory stack counts.  src: PC_PDB_2019
class GetItemCountFunctor {
public:
    GetItemCountFunctor(TESForm* apObject);

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) {
        TESBoundObject* pObj = arItem.pObject;
        if (listObjects.GetIndex(pObj) < listObjects.size)
            uiCount += arItem.SumStackCounts();
        return BSContainer::Continue;
    }

    BoundObjectScrapArray listObjects;
    unsigned int uiCount;
};

}

// Visitor passed to TESContainer::ForEachContainerObject for non-instantiated containers.  src: PC_PDB_2019
struct ContainerItemFunctor {
    BGSInventoryItem* ritem;
    GetItemCountFunctor* arFunctor;
};

extern "C" TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRefr);
extern "C" unsigned int TESContainer_ForEachContainerObject_lambda_e89c6a3b(TESContainer* apContainer, ContainerItemFunctor* apFunctor);
extern "C" ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

class Script : public TESForm {
public:
    static bool GetItemCountConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404c8b50
bool Script::GetItemCountConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (!TESObjectREFR_HasContainer(arData.pActionRef)) {
        if (Script_m_bSystemOutput != 0)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Calling Reference is not a Container Object");
        return true;
    }

    GetItemCountFunctor getItemCount(static_cast<TESForm*>(apParam1));
    BGSInventoryList* pInventoryList = arData.pActionRef->pInventoryList;
    if (pInventoryList) {
        pInventoryList->ForEach(getItemCount);
    } else {
        TESContainer* pContainer = TESObjectREFR_HasContainer(arData.pActionRef);
        if (pContainer) {
            ContainerItemFunctor func;
            func.ritem = &BGSInventoryItem::GetScratchItem();
            func.arFunctor = &getItemCount;
            TESContainer_ForEachContainerObject_lambda_e89c6a3b(pContainer, &func);
        }
    }

    afReturnValue = static_cast<float>(getItemCount.uiCount);
    if (Script_m_bSystemOutput != 0)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetItemCount >> %0.2f", afReturnValue);
    return true;
}
