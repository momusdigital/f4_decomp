// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "Setting.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObjectCELL.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"

// @f4 0x140d8a290  game/ai/Actor.cpp:36490
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_Actor_GetClothingValue {
// Source: disassembly of 0x140d8a290 + shared headers BSTEventSource.h, BSTArray.h, Setting.h, TESForm.h and the
// TESObjectREFR.h / BSReadWriteLock.h layouts (flag-only, Q5 debt); BGSInventoryList, BGSInventoryItem, its Stack and
// BSIntrusiveRefCounted layouts from the PC_PDB_2019 class facts; callee names from the PC_PDB_2019 symbols.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
class TESObjectREFR;
namespace BGSInventoryListEvent {
    struct Event;
}


// src: PC_PDB_2019 BSAutoReadLock (struct key as in the map's decorated names); members src: reasoned from the
// disassembly (lock on entry, null-checked unlock on exit)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }   // apLock: src: reasoned (parameter name)
    BSReadWriteLock* pLock;   // src: reasoned (the lock the destructor releases)
};

namespace BSContainer {
    enum ForEachResult {
        CONTINUE = 1   // src: reasoned (the walk goes on while the visitor returns 1)
    };
}

// src: PC_PDB_2019 BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount> (one pointer, pPtr, as the
// shared specialisations); written for any T because the nested Stack cannot be named before BGSInventoryItem is complete
template <class T>
class BSTSmartPointer<T, ::BSTSmartPointerIntrusiveRefCount> {
public:
    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 TESBoundObject (a TESForm)
class TESBoundObject : public TESForm {
};



class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstanceData);   // src: PC_PDB_2019 (map 0x140169b10)   // src: reasoned (local/parameter name)
};

namespace GamePlayFormulas {
    float CalculateItemValue(float afBaseValue, float afHealth);   // src: PC_PDB_2019 (map 0x1406649f0)   // src: reasoned (local/parameter name)
}

// src: PC_PDB_2019 BGSInventoryItem (size 0x10)
class BGSInventoryItem {
public:
    class Stack;   // src: PC_PDB_2019 BGSInventoryItem::Stack
    TBO_InstanceData* GetInstanceData(unsigned int auiStackIndex) const;   // src: PC_PDB_2019 (map 0x1401a61f0)   // src: reasoned (local/parameter name)
    bool IsEquipped(unsigned int auiStackIndex) const;   // src: PC_PDB_2019 (map 0x1401a6c20)   // src: reasoned (local/parameter name)
    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

// src: PC_PDB_2019 BGSInventoryItem::Stack (size 0x28; virtual destructor ??1Stack@BGSInventoryItem@@UEAA@XZ in the map)
class BGSInventoryItem::Stack : public BSIntrusiveRefCounted {
public:
    virtual ~Stack();
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spNextStack;   // 0x10
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtra;   // 0x18
    unsigned int uiCount;   // 0x20
    unsigned short usFlags;   // 0x24
};

// src: PC_PDB_2019 BGSInventoryList (size 0x80)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    BSReadWriteLock RWLock;   // 0x78
};

// src: reasoned (walks the items of BGSInventoryList::DataA)
// Q14: a one-pointer iterator object with no destructor, so the range walk keeps the game's registers
class ItemIterator {
public:
    explicit ItemIterator(const BGSInventoryItem* apItem) : pItem(apItem) {}   // src: reasoned (local/parameter name)
    const BGSInventoryItem& operator*() const { return *pItem; }
    const BGSInventoryItem* operator->() const { return pItem; }
    ItemIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const ItemIterator& arOther) const { return pItem != arOther.pItem; }   // src: reasoned (local/parameter name)
    const BGSInventoryItem* pItem;   // src: reasoned (current item)
};

// src: reasoned (first item, null when empty, as the disassembly's begin/end test shows)
// Q14: begin/end written as two helpers with this null-when-empty form to match the loop setup
inline ItemIterator ItemBegin(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& arArray) {   // src: reasoned (local/parameter name)
    const BGSInventoryItem* pFirst = 0;   // src: reasoned (local/parameter name)
    if (arArray.size)
        pFirst = static_cast<const BGSInventoryItem*>(arArray.QBuffer());
    return ItemIterator(pFirst);
}

// src: reasoned (one past the last item, null when empty)
inline ItemIterator ItemEnd(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& arArray) {   // src: reasoned (local/parameter name)
    const BGSInventoryItem* pLast;   // src: reasoned (local/parameter name)
    if (!arArray.size)
        pLast = 0;
    else
        pLast = static_cast<const BGSInventoryItem*>(arArray.QBuffer()) + arArray.size;
    return ItemIterator(pLast);
}

// TESObjectREFR.h layout plus the template this function inlines (Q5 debt: flag-only).
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // src: PC_PDB_2019 TESObjectREFR::ForEachEquippedItem<T> (map 0x140dd8540 for this visitor); body from the disassembly
    template <class T>
    void ForEachEquippedItem(T& arVisitor) const {   // src: reasoned (local/parameter name)
        BGSInventoryList* pList = pInventoryList;   // src: reasoned (local/parameter name)
        if (pList) {
            BSAutoReadLock lock(&pList->RWLock);   // src: reasoned (local name)
            for (ItemIterator it = ItemBegin(pList->DataA), itEnd = ItemEnd(pList->DataA); it != itEnd; ++it) {   // src: reasoned (local/parameter name)
                if (it->IsEquipped(0) && arVisitor(*it) != BSContainer::CONTINUE)
                    break;
            }
        }
    }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

// Actor.h's first base only (Q5 debt: flag-only); the function reads nothing past TESObjectREFR.
class Actor : public TESObjectREFR {
public:
    float GetClothingValue();
};

extern SettingT<GameSettingCollection> fClothingArmorScale;
extern SettingT<GameSettingCollection> fClothingArmorBase;

namespace {
    // src: map (anonymous-namespace class GetClothingValueVisitor, operator() at 0x140de6400)
    class GetClothingValueVisitor {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);   // src: reasoned (local/parameter name)   // 0x140de6400, carried below as GetClothingValueVisitor_operator_call
        float fValue;   // src: reasoned (running total, +0x0 in 0x140de6400)
        float fScale;   // src: reasoned (fClothingArmorScale, multiplies at +0x4)
        float fBase;    // src: reasoned (fClothingArmorBase, added at +0x8)
    };
}

// src: map (the visitor's operator() at 0x140de6400, compiled as its own function in this unit); this = the visitor
BSContainer::ForEachResult GetClothingValueVisitor_operator_call(GetClothingValueVisitor* apVisitor, const BGSInventoryItem& arItem);   // src: reasoned (local/parameter name)
inline BSContainer::ForEachResult GetClothingValueVisitor::operator()(const BGSInventoryItem& arItem) {
    return GetClothingValueVisitor_operator_call(this, arItem);
}

BSContainer::ForEachResult GetClothingValueVisitor_operator_call(GetClothingValueVisitor* apVisitor, const BGSInventoryItem& arItem) {   // src: reasoned (local/parameter name)
    GetClothingValueVisitor& visitor = *apVisitor;   // src: reasoned (local/parameter name)
    if (arItem.pObject && arItem.pObject->cFormType == 0x1d) {   // src: reasoned (form type 0x1d, armor)
        ExtraDataList* pExtra = arItem.spStackData.pPtr->spExtra.pPtr;   // Q14: named local, gives the game's temp register
        float fHealth = pExtra->GetHealthPerc();   // src: reasoned (local name)
        if (!(fHealth > 1.0f))   // Q14: written as the negated compare the disassembly shows (ja over the clamp)
            fHealth = 1.0f;
        const TESBoundObject* pObject = arItem.pObject;   // Q14: read before GetInstanceData, as the game reloads it
        float fItemValue = GamePlayFormulas::CalculateItemValue((float)TESValueForm::GetFormValue(pObject, arItem.GetInstanceData(0)), fHealth);   // src: reasoned (local/parameter name)
        float fTenths = fItemValue * 10.0f;   // src: reasoned (local/parameter name)
        int iTenths = (int)fTenths;   // src: reasoned (local/parameter name)
        iTenths += (fTenths - (float)iTenths >= 0.5f);
        visitor.fValue += (float)iTenths * 0.1f * visitor.fScale + visitor.fBase;
    }
    return BSContainer::CONTINUE;
}

// src: PC_PDB_2019 0x140d8a290
float Actor::GetClothingValue() {
    // Q14: the outer list check (also made inside ForEachEquippedItem) puts the visitor set-up after the null test
    float fValue = 0.0f;   // src: reasoned (local/parameter name)
    if (pInventoryList) {
        GetClothingValueVisitor visitor;   // src: PC_PDB_2019 local "visitor"
        visitor.fValue = 0.0f;
        visitor.fScale = fClothingArmorScale.uValue.f;
        visitor.fBase = fClothingArmorBase.uValue.f;
        ForEachEquippedItem(visitor);
        fValue = visitor.fValue;
    }
    return fValue > 100.0f ? 100.0f : fValue;
}
}   // namespace ns_Actor_GetClothingValue
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
