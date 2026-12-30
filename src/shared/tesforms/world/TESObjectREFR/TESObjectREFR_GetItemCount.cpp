// Source: disassembly of 0x140400080 + PC_PDB_2019 layouts (pdb TESObjectREFR, TESForm) + the verified inventory walk of
// TESObjectREFR::HasAliasedObject (0x1403f5de0)
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESFileContainer.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSSoundTagComponent.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
class TESObjectCELL;
class TESContainer;
template <class T> class BSScrapArray;
namespace BGSInventoryListEvent {
    struct Event;
}
class TESFile;
class TESObjectREFR;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;


// the form types this function tells apart (src: reasoned from the compares: 'KYWD' 4, 'CMPO' 8, 'LVLI' 0x38, 'FLST' 0x5e)
enum {
    FORM_TYPE_KEYWORD = 4,
    FORM_TYPE_COMPONENT = 8,
    FORM_TYPE_LEVELED_ITEM = 0x38,
    FORM_TYPE_FORM_LIST = 0x5e
};

class TESBoundObject : public TESForm {};
class BGSComponent : public TESForm {};


template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x0
};

namespace BSContainer {
    enum ForEachResult {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}


class BSAutoReadLock   // src: reasoned (scoped read lock)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;   // 0x0
};

// shared/misc/bgsinventoryitem.h (PDB size 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    static BGSInventoryItem& GetScratchItem();
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};


// shared/misc/bgsinventorylist.h (PDB size 0x80)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    typedef BSTArrayIterator<const BGSInventoryItem> const_iterator;
    const_iterator begin() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data)); }
    const_iterator end() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data) + DataA.size); }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    mutable BSReadWriteLock RWLock;   // 0x78
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList
{
public:
    ObjectRefHandle GetContainerReferenceHandle() const;
};

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* apObject);
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

inline bool operator==(const ObjectRefHandle& arLeft, const ObjectRefHandle& arRight) { return arLeft.iBits == arRight.iBits; }

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; private in TESForm, no map name)
TESContainer* TESForm_GetFormComponent_2(const TESBoundObject* apForm, unsigned int auiComponentType);

// the captures of the lambda TESObjectREFR::ForEachInventoryItem hands to TESContainer::ForEachContainerObject
template<class Functor> struct ContainerObjectClosure   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;   // 0x0
    const Functor& rFunctor;   // 0x8
};

struct lambda_12f4dc6f0acd1375e8369e306765b120;
struct lambda_254f362c49dba66913343643f266571f;
// TESContainer::ForEachContainerObject<lambda_12f4...> and BGSListForm::ForEachInList<lambda_254f...> (named in the map)
void TESContainer_ForEachContainerObject_lambda_12f4dc6f(TESContainer* apContainer, const ContainerObjectClosure<lambda_12f4dc6f0acd1375e8369e306765b120>& arClosure);
void BGSListForm_ForEachInList_lambda_254f362c(BGSListForm* apList, const lambda_254f362c49dba66913343643f266571f& arFunctor);

// TESObjectREFR.h layout, plus the members this file uses (Q5 debt: TESObjectREFR.h is flag-only)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetItemCount(unsigned int& arRetVal, TESForm* apItem, bool abCountComponents);
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFormType, bool abCountComponents, BSScrapArray<TESForm*>* apItems) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abCountComponents) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

static_assert(offsetof(TESObjectREFR, pInventoryList) == 0xf8, "pInventoryList");
static_assert(offsetof(BGSInventoryList, RWLock) == 0x78, "RWLock");

// The handle of a reference that may be null; a reference nobody holds any more gets the invalid handle.
inline ObjectRefHandle GetHandle(TESObjectREFR* apRef)   // src: reasoned (inline in the game)
{
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    ObjectRefHandle hNew(BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef));   // Q14: named copy (the game copies the created handle into a register; a direct return adds a frame pointer)
    return hNew;
}

// The lambda that adds up every item (a base container's leveled lists are not items).
struct lambda_12f4dc6f0acd1375e8369e306765b120
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (pThis->pInventoryList || arItem.pObject->cFormType != FORM_TYPE_LEVELED_ITEM) {
            ruiCount += arItem.SumStackCounts();
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }

    TESObjectREFR* pThis;   // 0x0
    unsigned int& ruiCount;   // 0x8
};

// The lambda that adds up the items of every form in a form list (its body is in ForEachInList's own copy).
struct lambda_254f362c49dba66913343643f266571f
{
    unsigned int& ruiCount;   // 0x0
    TESObjectREFR* pThis;   // 0x8
    bool& rbCountComponents;   // 0x10
};

// How many of an item (a keyword, a component, an object, a form list or a reference) the reference holds; with no
// item, how many items in all.
// src: PC_PDB_2019 0x140400080
bool TESObjectREFR::GetItemCount(unsigned int& arRetVal, TESForm* apItem, bool abCountComponents)
{
    bool bResult = true;   // Q14: single exit (with an early return false the form type goes to eax and the game's reloads of this vanish)
    if (apItem) {
        if (apItem->cFormType == FORM_TYPE_KEYWORD) {
            arRetVal = GetKeywordItemCount(static_cast<BGSKeyword*>(apItem), ENUM_FORM_ID(0), false, 0);
        } else if (apItem->cFormType == FORM_TYPE_COMPONENT) {
            arRetVal = GetComponentItemCount(static_cast<BGSComponent*>(apItem), abCountComponents);
        } else if (apItem->IsBoundObject()) {
            arRetVal = GetInventoryObjectCount(static_cast<TESBoundObject*>(apItem));
        } else if (apItem->cFormType == FORM_TYPE_FORM_LIST) {
            unsigned int uicount = 0;
            const lambda_254f362c49dba66913343643f266571f kFunctor = { uicount, this, abCountComponents };
            BGSListForm_ForEachInList_lambda_254f362c(static_cast<BGSListForm*>(apItem), kFunctor);
            arRetVal += uicount;
        } else if (apItem->IsReference()) {
            arRetVal = static_cast<TESObjectREFR*>(apItem)->spExtraList.pPtr->GetContainerReferenceHandle() == GetHandle(this);
        } else {
            bResult = false;
        }
    } else {
        unsigned int uicount = 0;
        const lambda_12f4dc6f0acd1375e8369e306765b120 kFunctor = { this, uicount };
        // ForEachInventoryItem(kFunctor, false) with BGSInventoryList::ForEach, inline in the game (Q14: written out here; VS2012
        // keeps the template out of line in a function this size)
        BGSInventoryList* pList = pInventoryList;
        if (pList) {
            BSAutoReadLock kLock(&pList->RWLock);
            for (BGSInventoryList::const_iterator it = pList->begin(), itEnd = pList->end(); it != itEnd; ++it) {
                if (kFunctor(*it) != BSContainer::FOR_EACH_CONTINUE) {
                    break;
                }
            }
        } else {
            TESContainer* pContainer = data.pObjectReference ? TESForm_GetFormComponent_2(data.pObjectReference, 'TNCC') : 0;   // src: reasoned (the container component's type, as the game passes it)
            if (pContainer) {
                ContainerObjectClosure<lambda_12f4dc6f0acd1375e8369e306765b120> kClosure = { BGSInventoryItem::GetScratchItem(), kFunctor };
                TESContainer_ForEachContainerObject_lambda_12f4dc6f(pContainer, kClosure);
            }
        }
        arRetVal = uicount;
    }
    return bResult;
}
