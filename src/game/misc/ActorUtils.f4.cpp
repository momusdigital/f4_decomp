// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "AIProcess.h"
#include "BSSpinLock.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/TESClass.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSEquipSlot.h"

// @f4 0x140ca6040  game/misc/ActorUtils.cpp:465
namespace ns_ActorUtils_CalculateDamageTypeResistances {
class TESActorBase;
extern TESClass* Actor_GetClass(Actor* self);
extern TESActorBase* Actor_GetActorBase(const Actor* self);
extern void Actor_ResetArmorRating(Actor* self);

class BGSDamageType : public TESForm {
public:
    struct Data {
        ActorValueInfo* pResistance;
        MagicItem* pSpell;
    } kData;
    ActorValueInfo* GetResistance() const { return kData.pResistance; }
};

class TESDataHandler {
public:
    struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
        TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
    };
    enum { kDamageType = 12 };
    char eventSources[0x60];
    void* pObjectList;
    FormArray pFormArrayA[159];
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

template<class A, class B> struct BSTTuple {
    A first;
    B second;
};
template<class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
public:
    struct Page { T entries[N]; Page* next; };
    Page* head;
    Page** next;
    Page* tail;
    Page* freePages;
    T* endPos;
    T* beginPos;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~BSTObjectArena();
};
typedef BSTTuple<ActorValueInfo const&, float> SavedValue;
typedef BSTObjectArena<SavedValue, BSTObjectArenaScrapAlloc, 32> SavedValues;

struct CollectDamageType {
    TESRace*& race;
    TESClass*& actorClass;
    TESActorBase*& actorBase;
    SavedValues& saved;
    Actor& actor;
};
extern int ActorUtils_lambda_3150f22a_operator_call(CollectDamageType*, BGSDamageType*);

struct ResistanceEntry {
    const BGSDamageType* type;
    int value;
    ResistanceEntry* next;
};

struct ResistanceIterator {
    ResistanceEntry* current;
    ResistanceEntry* limit;
    ResistanceIterator() : current(0), limit(0) {}
    ResistanceIterator(const ResistanceIterator& other) : current(other.current), limit(other.limit) {}
    bool occupiedOrEnd() const { return !(current < limit && !current->next); }
    void skipEmpty() { while (!occupiedOrEnd()) ++current; }
    void advance() { do { ++current; } while (current < limit && !current->next); }
};
struct ResistanceTable {
    unsigned flags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    ResistanceEntry* sentinel;
    void* heap;
    ResistanceEntry* entries;
    __forceinline ResistanceEntry* end() const { return entries ? entries + capacity : 0; }
    ResistanceIterator begin() const {
        ResistanceIterator it;
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skipEmpty();
        }
        return ResistanceIterator(it);
    }
};
extern void BSTScatterTableBase_dtor_BGSDamageType(ResistanceTable*);
namespace {
class ResistanceCollection {
public:
    ResistanceCollection(Actor const*);
    ~ResistanceCollection() { BSTScatterTableBase_dtor_BGSDamageType(&resistances); }
    const Actor* actor;
    ResistanceTable resistances;
};
}

namespace ActorUtils {
// src: PC_PDB_2019 0x140ca6040
void CalculateDamageTypeResistances(Actor& arActor) {
    SavedValues saveValuesA;
    TESRace* pactorRace = arActor.pRace;
    TESClass* pactorClass = Actor_GetClass(&arActor);
    TESActorBase* pactorBase = Actor_GetActorBase(&arActor);
    CollectDamageType collect = { pactorRace, pactorClass, pactorBase, saveValuesA, arActor };
    const TESDataHandler::FormArray& types = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[TESDataHandler::kDamageType];
    for (auto p = types.begin(), end = types.end(); p != end; ++p) {
        if (*p && !ActorUtils_lambda_3150f22a_operator_call(&collect, static_cast<BGSDamageType*>(*p)))
            break;
    }
    ResistanceCollection collection(&arActor);
    ResistanceTable& table = collection.resistances;
    auto visit = [&](const BGSDamageType* type, int value) {
        ActorValueInfo* resistance = type ? type->GetResistance() : 0;
        if (resistance && value)
            arActor.SetBaseActorValue(*resistance, static_cast<float>(value));
    };
    ResistanceIterator it = table.begin();
    while (it.current != table.end()) {
        const BGSDamageType* type = 0;
        int value = 0;
        if (it.current) {
            type = it.current->type;
            value = it.current->value;
        }
        visit(type, value);
        it.advance();
    }
    Actor_ResetArmorRating(&arActor);
    SavedValues::Page* page = saveValuesA.head;
    SavedValue* saved = saveValuesA.beginPos;
    SavedValue* pageEnd = page->entries + 32;
    for (unsigned remaining = saveValuesA.size; remaining; ) {
        --remaining;
        arActor.ModBaseActorValue(saved->first, saved->second);
        if (++saved >= pageEnd) {
            page = page->next;
            if (page) {
                saved = page->entries;
                pageEnd = saved + 32;
            }
        }
    }
}
}
}   // namespace ns_ActorUtils_CalculateDamageTypeResistances

// @f4 0x140ca6250  game/misc/ActorUtils.cpp:678
namespace ns_ActorUtils_ModifyEquippedItemActorValueProperties {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class Actor;


// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (Actor: pInventoryList at 0xf8)
class Actor
{
public:
    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The lambda of ModifyEquippedItemActorValueProperties: applies the actor value properties of an equipped item.
class ModifyEquippedItemLambda
{
public:
    BSContainer::ForEachResult ActorUtils_lambda_1d0727b0_operator_call(const BGSInventoryItem& arItem) const;

    Actor& rActor;
};

namespace ActorUtils
{
    void ModifyEquippedItemActorValueProperties(Actor& arActor);
}

// Applies the actor value properties of every equipped item of the actor.
// src: PC_PDB_2019 0x140ca6250
void ActorUtils::ModifyEquippedItemActorValueProperties(Actor& arActor)
{
    const ModifyEquippedItemLambda kLambda = { arActor };
    const BGSInventoryList* pList = arActor.pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).IsEquipped(0) && kLambda.ActorUtils_lambda_1d0727b0_operator_call(*it) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_ActorUtils_ModifyEquippedItemActorValueProperties

// @f4 0x140ca6590  game/misc/ActorUtils.cpp:655
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorUtils_UnequipItems {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class ActorValueInfo;
class ActorEquipManager;

class ActorEquipManager;

// Instance data of an object instance, reference counted.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
};

// Counted reference to instance data: releases it when the count drops to zero.
struct InstanceDataPtr
{
    TBO_InstanceData* object;

    ~InstanceDataPtr() throw()
    {
        TBO_InstanceData* instance = object;
        if (instance && _InterlockedDecrement(reinterpret_cast<long*>(&instance->refCount)) == 0)
            delete instance;
    }
};

// A base object together with its instance data.
class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;
};


// One equipped item: the object instance, its equip slot, its index and its data.
struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    NiPointer<NiRefObject> data;
};

// Iterator over a BSTArray's elements.
template <class T>
struct BSTArrayConstIterator
{
    const T* current;

    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++()
    {
        BSTArrayConstIterator<T>::operator++();
        return *this;
    }
};

// A BSTArray whose buffer lives on the scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    __forceinline BSTArrayIterator<T> begin()
    {
        T* first = data;
        if (size == 0)
            first = nullptr;
        return BSTArrayIterator<T>(first);
    }

    __forceinline BSTArrayIterator<T> end()
    {
        if (size == 0)
            return BSTArrayIterator<T>(nullptr);
        return BSTArrayIterator<T>(data + size);
    }

    ~BSScrapArray() throw() {}

    static __forceinline void DestructItems(T* items, uint32_t first, uint32_t count)
    {
        if (count)
        {
            // Q14: Walk the slot records by their instance-data member during destruction.
            const size_t instanceOffset = offsetof(T, item) + offsetof(BGSObjectInstance, instanceData);
            unsigned char* cursor = reinterpret_cast<unsigned char*>(&items[first].item.instanceData);
            size_t remaining = count;
            do
            {
                T* item = reinterpret_cast<T*>(cursor - instanceOffset);
                item->data.~NiPointer();
                reinterpret_cast<InstanceDataPtr*>(cursor)->~InstanceDataPtr();
                cursor += sizeof(T);
            } while (--remaining);
        }
    }
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

extern "C" {

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess*);
void* AIProcess_GetEquippedItemArray(AIProcess*);
void BSTArray_CopyTo_EquippedItem(void*, BSScrapArray<EquippedItem>*);
bool BGSEquipSlot_ConditionRequired(const BGSEquipSlot*, const ActorValueInfo&);
void ActorEquipManager_UnequipSlot(ActorEquipManager*, Actor&, const BGSEquipSlot*, bool, bool);
}

class ActorUtils
{
public:
    static void UnequipItems(Actor& arActor, const ActorValueInfo& arCondition);
};

// src: PC_PDB_2019 0x140ca6590
void ActorUtils::UnequipItems(Actor& arActor, const ActorValueInfo& arCondition)
{
    if (arActor.pCurrentProcess)
    {
        BSScrapArray<EquippedItem> equippedItemArray;
        AIProcess* currentProcess = arActor.pCurrentProcess;
        BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(currentProcess);
        if (lock)
            lock->Lock();
        void* items = AIProcess_GetEquippedItemArray(currentProcess);
        if (items)
            BSTArray_CopyTo_EquippedItem(items, &equippedItemArray);
        if (lock)
            lock->Unlock();

        EquippedItem* buffer = static_cast<EquippedItem*>(equippedItemArray.data);
        uint32_t count = equippedItemArray.size;
        EquippedItem* first = buffer;
        if (count == 0)
            first = nullptr;
        BSTArrayIterator<EquippedItem> item(first);
        const EquippedItem* last = count == 0 ? nullptr : buffer + count;
        if (item.current != last)
        {
            do
            {
                if (BGSEquipSlot_ConditionRequired((*item).equipSlot, arCondition))
                {
                    ActorEquipManager_UnequipSlot(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, arActor, (*item).equipSlot, true, false);
                    count = equippedItemArray.size;
                    buffer = static_cast<EquippedItem*>(equippedItemArray.data);
                    break;
                }
            } while ((++item).current != last);
        }
        if (buffer)
        {
            BSScrapArray<EquippedItem>::DestructItems(buffer, 0, count);
            equippedItemArray.Deallocate();
            equippedItemArray.size = 0;
        }
    }
}
}   // namespace ns_ActorUtils_UnequipItems
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140ca6ce0  game/misc/ActorUtils.cpp:837
namespace ns_ActorUtils_InCanUseForCombatFurniture {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture() const; // AIProcess::GetOccupiedFurniture
};

class Actor : public TESObjectREFR
{
public:
    // The actor state flags (offset 0x134) and pCurrentProcess (offset 0x300) are not in the shared headers yet.
    unsigned int QActorStateFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134); }
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class TESFurniture
{
public:
    static bool CanUseForCombat(const TESObjectREFR& arFurniture);
};

namespace ActorUtils
{
    bool InCanUseForCombatFurniture(const Actor& arActor);
}

// src: PC_PDB_2019 0x140ca6ce0
bool ActorUtils::InCanUseForCombatFurniture(const Actor& arActor)
{
    bool bResult = false;
    AIProcess* pProcess = (arActor.QActorStateFlags() & 0xC0000) ? arActor.QCurrentProcess() : 0;
    if (pProcess)
    {
        BSPointerHandle<TESObjectREFR> hcurFur = pProcess->GetOccupiedFurniture();
        NiPointer<TESObjectREFR> spfurptr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurFur, spfurptr);
        bResult = spfurptr && TESFurniture::CanUseForCombat(*spfurptr);
    }
    return bResult;
}
}   // namespace ns_ActorUtils_InCanUseForCombatFurniture

// @f4 0x140ca6e10  game/misc/ActorUtils.cpp:900
namespace ns_ActorUtils_SnapIntoInteraction {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};


// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count first)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    unsigned int uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pObject;
};

class Actor;

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; virtual functions up to Get3D)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual bool SnapToFurniture(TESObjectREFR& arFurniture, unsigned int auiMarker);   // slot 205 (+0x668)
    virtual bool SnapToInteraction();                                                   // slot 206 (+0x670)

    bool IsFurniture() const;
    bool HasFreeMarker(bool abIgnoreReserved);
    unsigned int GetFirstFreeMarkerIndex(const Actor* apActor, bool abIgnoreReserved);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x12];
    unsigned char cFormType;             // 0x1a
    char cFormData1B[0x05];
    BSHandleRefObject kHandleRefObject;  // 0x20
};

enum
{
    FORM_TYPE_ACHR = 0x41,
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300, the interaction flags at 0x43c)
class Actor : public TESObjectREFR
{
public:
    void CreateAndAssignInteraction(Actor& arTarget, BSTSmartPointer<RefrInteraction>& arspInteraction);
    // Whether the actor can be snapped into an interaction (flag 1 of the flags at 0x43c).
    bool GetAllowInteraction() const { return (uiFlags43C >> 1) & 1; }

    char cActorData030[0x2d0];
    AIProcess* pCurrentProcess;   // 0x300
    char cActorData308[0x134];
    unsigned int uiFlags43C;      // 0x43c
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture() const;   // GetOccupiedFurniture
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRefr);
    return spRefr;
}

namespace ActorUtils
{
    bool SnapIntoInteraction(Actor& arActor, TESObjectREFR& arTarget);
}

// Puts the actor straight into the target: an interaction with an actor, or a free marker of furniture.
// src: PC_PDB_2019 0x140ca6e10
bool ActorUtils::SnapIntoInteraction(Actor& arActor, TESObjectREFR& arTarget)
{
    bool bSnapped = false;
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (pProcess)
    {
        NiPointer<TESObjectREFR> spoccupiedFurn(GetSmartPointer(pProcess->GetOccupiedFurniture()));
        if (spoccupiedFurn && spoccupiedFurn == &arTarget)
            bSnapped = true;
        else if (arActor.Get3D() && arTarget.Get3D())
        {
            Actor* pTargetActor = arTarget.cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(&arTarget) : 0;
            if (pTargetActor && pTargetActor->GetAllowInteraction())
            {
                BSTSmartPointer<RefrInteraction> spinteraction;
                arActor.CreateAndAssignInteraction(*pTargetActor, spinteraction);
                bSnapped = arActor.SnapToInteraction();
            }
            else if (arTarget.IsFurniture() && arTarget.HasFreeMarker(true))
                bSnapped = arActor.SnapToFurniture(arTarget, arTarget.GetFirstFreeMarkerIndex(&arActor, true));
        }
    }
    return bSnapped;
}
}   // namespace ns_ActorUtils_SnapIntoInteraction

// @f4 0x140ca8b70  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_ee49d3d5 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
    uint8_t auiData1B[0x284 - 0x1B];
    float fData284;      // +0x284
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x20];
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        **ppTotal += arItem.pObject->fData284;
        return BSContainer::kContinue;
    }

    float** ppTotal;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140ca8b70
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = GetEquippedItemArray();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                if (arFunctor(rItem) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_ee49d3d5

// @f4 0x140ca9670  game/misc/ActorUtils.cpp:392
namespace ns_ResistanceCollection_ctor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (class name and the bound members)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char BSTScatterTableKernel_deadbeef_BGSDamageType[];   // the scatter table's end-of-chain sentinel ("deadbeef")

// The engine's scatter-table hash map on the thread's scrap heap.  src: PC_PDB_2019 (class name).  Reasoned layout.
struct ScrapHashMap {
    // The scrap-heap allocator: the heap, then the entry block.  Reasoned layout.
    struct ScrapAllocator {
        ScrapAllocator() : pScrapHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}

        ScrapHeap* pScrapHeap;
        void* pEntries;
    };

    ScrapHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(BSTScatterTableKernel_deadbeef_BGSDamageType) { kAllocator.pEntries = nullptr; }

    unsigned __int64 uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    void* pSentinel;            // +0x18
    ScrapAllocator kAllocator;       // +0x20
};


// Holds a read lock for a scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

struct BGSInventoryItemArray;

// src: PC_PDB_2019 (class name).  Reasoned layout.
struct BGSInventoryList {
    char Unknown00[0x58];
    char kItems[0x20];             // +0x58  BSTArray<BGSInventoryItem>
    BSReadWriteLock kLock;         // +0x78
};

namespace {
    class ResistanceCollection;

    // The visitor handed to the inventory's ForEach: it captures the collection.  Reasoned name.
    struct CollectResistances {
        ResistanceCollection* pCollection;
    };
}

// BSTArray<BGSInventoryItem>::ForEach<lambda> (bound in the shared symbol map)
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(void* apItems, const CollectResistances& arVisitor);

// src: PC_PDB_2019 (class name).  Reasoned layout of the members read here.
class AIProcess;
class Actor {
public:
    char Unknown000[0xf8];
    BGSInventoryList* pInventoryList;   // +0xf8
    char Unknown100[0x200];
    AIProcess* pCurrentProcess;              // +0x300
};

namespace {

    // src: PC_PDB_2019 (class name)
    class ResistanceCollection {
    public:
        ResistanceCollection(const Actor* apTarget);

        ScrapHashMap kResistances;
    };

    // src: PC_PDB_2019 0x140ca9670
    ResistanceCollection::ResistanceCollection(const Actor* apTarget)
    {
        if (apTarget && apTarget->pCurrentProcess) {
            BGSInventoryList* pList = apTarget->pInventoryList;
            if (pList) {
                const CollectResistances kVisitor = { this };
                BSAutoReadLock kLocker(&pList->kLock);
                BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(pList->kItems, kVisitor);
            }
        }
    }

}  // namespace
}   // namespace ns_ResistanceCollection_ctor
